#include "log/log.h"

#include <gtest/gtest.h>

#include <filesystem>
#include <string>
#include <vector>

#include "fs/file.h"

namespace rookie::base {
namespace {

std::filesystem::path temp_dir(const std::string& name) {
    auto dir = std::filesystem::temp_directory_path() / ("rookie_base_log_test_" + name);
    std::error_code error;
    std::filesystem::remove_all(dir, error);
    std::filesystem::create_directories(dir, error);
    return dir;
}

TEST(LogTest, LevelToStringAndParse) {
    EXPECT_EQ(to_string(LogLevel::kTrace), "trace");
    EXPECT_EQ(to_string(LogLevel::kCritical), "critical");
    EXPECT_EQ(to_string(LogLevel::kOff), "off");

    LogLevel level = LogLevel::kInfo;
    EXPECT_TRUE(parse_log_level("warning", level));
    EXPECT_EQ(level, LogLevel::kWarn);
    EXPECT_TRUE(parse_log_level("ERR", level));
    EXPECT_EQ(level, LogLevel::kError);
    EXPECT_TRUE(parse_log_level("debug", level));
    EXPECT_EQ(level, LogLevel::kDebug);
    EXPECT_FALSE(parse_log_level("nope", level));
}

TEST(LogTest, FiltersByLevelAndInvokesInjectedSink) {
    auto& logger = Logger::instance();
    logger.clear_sinks();

    struct CapturedRecord {
        LogLevel level;
        std::string tag;
        std::string message;
    };
    std::vector<CapturedRecord> records;
    logger.add_sink([&records](const LogRecord& record) {
        records.push_back({record.level, std::string(record.tag), std::string(record.message)});
    });

    LogConfig config;
    config.console = false;
    config.level = LogLevel::kWarn;
    config.tag = "unit";
    logger.configure(config);

    RLOGI("hidden {}", 1);
    RLOGW("shown {}", 2);
    RLOGE("shown too");
    RLOGC("critical");

    ASSERT_EQ(records.size(), 3u);
    EXPECT_EQ(records[0].level, LogLevel::kWarn);
    EXPECT_EQ(records[0].message, "shown 2");
    EXPECT_EQ(records[0].tag, "unit");
    EXPECT_EQ(records[1].level, LogLevel::kError);
    EXPECT_EQ(records[2].level, LogLevel::kCritical);
    EXPECT_FALSE(logger.should_log(LogLevel::kInfo));
    EXPECT_TRUE(logger.should_log(LogLevel::kWarn));

    logger.set_level(LogLevel::kOff);
    EXPECT_FALSE(logger.should_log(LogLevel::kCritical));
    records.clear();
    RLOGC("dropped");
    EXPECT_TRUE(records.empty());

    logger.clear_sinks();
    logger.configure(LogConfig{});
}

TEST(LogTest, SupportsPerRepositoryTag) {
    auto& logger = Logger::instance();
    logger.clear_sinks();
    std::string captured_tag;
    logger.add_sink([&captured_tag](const LogRecord& record) {
        captured_tag = record.tag;
    });

    LogConfig config;
    config.console = false;
    logger.configure(config);
    logger.set_tag("nle");
    EXPECT_EQ(logger.tag(), "nle");
    RLOGI("from nle");
    EXPECT_EQ(captured_tag, "nle");

    logger.clear_sinks();
    logger.configure(LogConfig{});
}

TEST(LogTest, WritesToFileAndAppendsDefaultNameForDirectory) {
    const auto dir = temp_dir("file");
    auto& logger = Logger::instance();
    logger.clear_sinks();

    LogConfig config;
    config.console = false;
    config.path = dir.string();
    config.level = LogLevel::kInfo;
    config.tag = "filetag";
    logger.configure(config);

    EXPECT_EQ(logger.path(), (dir / "rookie.log").string());
    RLOGI("hello file");
    logger.flush();

    auto content = read_file(dir / "rookie.log");
    ASSERT_TRUE(content.ok()) << to_string(content.status());
    EXPECT_NE(content.value().find("hello file"), std::string::npos);
    EXPECT_NE(content.value().find("filetag"), std::string::npos);

    logger.configure(LogConfig{});
    std::error_code error;
    std::filesystem::remove_all(dir, error);
}

}  // namespace
}  // namespace rookie::base
