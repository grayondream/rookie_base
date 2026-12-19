#pragma once

#include <format>
#include <string>
#include <string_view>
#include <utility>

namespace rookie::base {

// Error codes shared by every repository. Subsystem-specific errors are carried in the
// Status message or mapped to the closest generic code; new codes are added here only when
// they are meaningful across repositories.
enum class ErrorCode {
    kOk = 0,
    kInvalidArgument,
    kOutOfRange,
    kShapeMismatch,
    kNotFound,
    kAlreadyExists,
    kIoError,
    kNotSupported,
    kNotImplemented,
    kTimeout,
    kCancelled,
    kInternal,
};

[[nodiscard]] std::string_view to_string(ErrorCode code) noexcept;

// Value-style error carrier: copyable, movable, never throws on construction.
// A default-constructed Status is success (kOk, empty message).
class Status {
public:
    Status() = default;

    static Status success() {
        return {};
    }

    static Status error(ErrorCode code, std::string message) {
        if (code == ErrorCode::kOk) {
            return {};
        }
        return Status{code, std::move(message)};
    }

    template <typename... Args>
    static Status errorf(ErrorCode code, std::format_string<Args...> fmt, Args&&... args) {
        if (code == ErrorCode::kOk) {
            return {};
        }
        return Status{code, std::format(fmt, std::forward<Args>(args)...)};
    }

    [[nodiscard]] bool ok() const noexcept {
        return code_ == ErrorCode::kOk;
    }

    [[nodiscard]] ErrorCode code() const noexcept {
        return code_;
    }

    [[nodiscard]] const std::string& message() const noexcept {
        return message_;
    }

private:
    Status(ErrorCode code, std::string message) : code_(code), message_(std::move(message)) {}

    ErrorCode code_{ErrorCode::kOk};
    std::string message_{};
};

[[nodiscard]] std::string to_string(const Status& status);

// Makes Status usable in boolean contexts: true means success.
[[nodiscard]] inline bool operator==(const Status& lhs, const Status& rhs) noexcept {
    return lhs.code() == rhs.code() && lhs.message() == rhs.message();
}

}  // namespace rookie::base
