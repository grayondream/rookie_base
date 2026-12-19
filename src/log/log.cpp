#include "log/log.h"

#include <spdlog/sinks/null_sink.h>
#include <spdlog/sinks/rotating_file_sink.h>
#include <spdlog/sinks/stdout_color_sinks.h>
#include <spdlog/spdlog.h>

#include <array>
#include <cctype>
#include <cstddef>
#include <filesystem>
#include <memory>
#include <mutex>
#include <stdexcept>
#include <string>
#include <string_view>
#include <system_error>
#include <utility>
#include <vector>

namespace rookie::base {
namespace {

constexpr spdlog::level::level_enum to_spdlog_level(LogLevel level) noexcept {
    switch (level) {
        case LogLevel::kTrace:
            return spdlog::level::trace;
        case LogLevel::kDebug:
            return spdlog::level::debug;
        case LogLevel::kInfo:
            return spdlog::level::info;
        case LogLevel::kWarn:
            return spdlog::level::warn;
        case LogLevel::kError:
            return spdlog::level::err;
        case LogLevel::kCritical:
            return spdlog::level::critical;
        case LogLevel::kOff:
            return spdlog::level::off;
    }
    return spdlog::level::info;
}

std::string normalize_log_path(std::string_view raw) {
    if (raw.empty()) {
        return {};
    }

    std::filesystem::path path(raw);
    bool is_directory = raw.back() == '/' || raw.back() == '\\';

    if (!is_directory) {
        std::error_code error;
        is_directory = std::filesystem::is_directory(path, error);
    }

    if (is_directory) {
        path /= "rookie.log";
    }
    return path.string();
}

std::shared_ptr<spdlog::logger> make_logger(const LogConfig& config) {
    std::vector<spdlog::sink_ptr> sinks;
    sinks.reserve(2);

    if (config.console) {
        sinks.push_back(std::make_shared<spdlog::sinks::stdout_color_sink_mt>());
    }
    if (!config.path.empty()) {
        sinks.push_back(std::make_shared<spdlog::sinks::rotating_file_sink_mt>(
            config.path, config.max_file_size, config.max_files));
    }
    if (sinks.empty()) {
        sinks.push_back(std::make_shared<spdlog::sinks::null_sink_mt>());
    }

    auto name = config.tag.empty() ? std::string{"rookie"} : config.tag;
    auto logger = std::make_shared<spdlog::logger>(std::move(name), sinks.begin(), sinks.end());
    logger->set_pattern(config.pattern);
    logger->set_level(to_spdlog_level(config.level));
    logger->flush_on(spdlog::level::warn);
    return logger;
}

constexpr bool equals_ignore_case(std::string_view lhs, std::string_view rhs) noexcept {
    if (lhs.size() != rhs.size()) {
        return false;
    }
    for (std::size_t index = 0; index < lhs.size(); ++index) {
        const auto left = static_cast<unsigned char>(lhs[index]);
        const auto right = static_cast<unsigned char>(rhs[index]);
        if (std::tolower(left) != std::tolower(right)) {
            return false;
        }
    }
    return true;
}

}  // namespace

struct Logger::Impl {
    mutable std::mutex mutex;
    LogConfig config;
    std::shared_ptr<spdlog::logger> logger;
    std::vector<LogSink> extra_sinks;
};

Logger& Logger::instance() {
    static Logger logger;
    return logger;
}

Logger::Logger() : impl_(std::make_unique<Impl>()) {
    configure(LogConfig{});
}

Logger::~Logger() {
    try {
        flush();
    } catch (...) {
    }
}

void Logger::configure(const LogConfig& config) {
    LogConfig normalized = config;

    try {
        if (!normalized.path.empty()) {
            normalized.path = normalize_log_path(normalized.path);
            const auto parent = std::filesystem::path(normalized.path).parent_path();
            if (!parent.empty()) {
                std::filesystem::create_directories(parent);
            }
        }

        auto logger = make_logger(normalized);

        std::lock_guard<std::mutex> lock(impl_->mutex);
        impl_->logger = std::move(logger);
        impl_->config = std::move(normalized);
    } catch (const std::exception& error) {
        throw std::runtime_error("failed to configure logger: " + std::string(error.what()));
    }
}

void Logger::set_level(LogLevel level) {
    std::lock_guard<std::mutex> lock(impl_->mutex);
    impl_->config.level = level;
    impl_->logger->set_level(to_spdlog_level(level));
}

LogLevel Logger::level() const {
    std::lock_guard<std::mutex> lock(impl_->mutex);
    return impl_->config.level;
}

void Logger::set_tag(std::string_view tag) {
    LogConfig next;
    {
        std::lock_guard<std::mutex> lock(impl_->mutex);
        next = impl_->config;
    }
    next.tag = tag.empty() ? std::string{"rookie"} : std::string(tag);
    configure(next);
}

std::string Logger::tag() const {
    std::lock_guard<std::mutex> lock(impl_->mutex);
    return impl_->config.tag;
}

void Logger::set_path(std::string_view path) {
    LogConfig next;
    {
        std::lock_guard<std::mutex> lock(impl_->mutex);
        next = impl_->config;
    }
    next.path = std::string(path);
    configure(next);
}

std::string Logger::path() const {
    std::lock_guard<std::mutex> lock(impl_->mutex);
    return impl_->config.path;
}

void Logger::flush() {
    std::lock_guard<std::mutex> lock(impl_->mutex);
    impl_->logger->flush();
}

bool Logger::should_log(LogLevel level) const {
    std::lock_guard<std::mutex> lock(impl_->mutex);
    return impl_->config.level != LogLevel::kOff && level >= impl_->config.level;
}

void Logger::log(LogLevel level, std::string_view message) {
    std::vector<LogSink> sinks;
    std::string tag;
    {
        std::lock_guard<std::mutex> lock(impl_->mutex);
        if (impl_->config.level == LogLevel::kOff || level < impl_->config.level) {
            return;
        }
        impl_->logger->log(to_spdlog_level(level), message);
        tag = impl_->config.tag;
        sinks = impl_->extra_sinks;
    }
    if (!sinks.empty()) {
        const LogRecord record{level, tag, message};
        for (const auto& sink : sinks) {
            sink(record);
        }
    }
}

void Logger::add_sink(LogSink sink) {
    if (!sink) {
        return;
    }
    std::lock_guard<std::mutex> lock(impl_->mutex);
    impl_->extra_sinks.push_back(std::move(sink));
}

void Logger::clear_sinks() {
    std::lock_guard<std::mutex> lock(impl_->mutex);
    impl_->extra_sinks.clear();
}

std::string_view to_string(LogLevel level) noexcept {
    const auto index = static_cast<std::size_t>(level);
    if (index > static_cast<std::size_t>(LogLevel::kOff)) {
        return "info";
    }
    switch (level) {
        case LogLevel::kTrace:
            return "trace";
        case LogLevel::kDebug:
            return "debug";
        case LogLevel::kInfo:
            return "info";
        case LogLevel::kWarn:
            return "warn";
        case LogLevel::kError:
            return "error";
        case LogLevel::kCritical:
            return "critical";
        case LogLevel::kOff:
            return "off";
    }
    return "info";
}

bool parse_log_level(std::string_view name, LogLevel& out) noexcept {
    static constexpr std::array<LogLevel, 7> kLevels{
        LogLevel::kTrace, LogLevel::kDebug, LogLevel::kInfo,    LogLevel::kWarn,
        LogLevel::kError, LogLevel::kCritical, LogLevel::kOff,
    };
    for (const auto level : kLevels) {
        if (equals_ignore_case(name, to_string(level))) {
            out = level;
            return true;
        }
    }
    if (equals_ignore_case(name, "warning")) {
        out = LogLevel::kWarn;
        return true;
    }
    if (equals_ignore_case(name, "err")) {
        out = LogLevel::kError;
        return true;
    }
    return false;
}

}  // namespace rookie::base
