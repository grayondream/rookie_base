#include "error/status.h"

#include <string>
#include <string_view>

namespace rookie::base {
namespace {

std::string_view code_name(ErrorCode code) noexcept {
    switch (code) {
        case ErrorCode::kOk:
            return "ok";
        case ErrorCode::kInvalidArgument:
            return "invalid_argument";
        case ErrorCode::kOutOfRange:
            return "out_of_range";
        case ErrorCode::kShapeMismatch:
            return "shape_mismatch";
        case ErrorCode::kNotFound:
            return "not_found";
        case ErrorCode::kAlreadyExists:
            return "already_exists";
        case ErrorCode::kIoError:
            return "io_error";
        case ErrorCode::kNotSupported:
            return "not_supported";
        case ErrorCode::kNotImplemented:
            return "not_implemented";
        case ErrorCode::kTimeout:
            return "timeout";
        case ErrorCode::kCancelled:
            return "cancelled";
        case ErrorCode::kInternal:
            return "internal";
    }
    return "unknown";
}

}  // namespace

std::string_view to_string(ErrorCode code) noexcept {
    return code_name(code);
}

std::string to_string(const Status& status) {
    if (status.ok()) {
        return "ok";
    }
    if (status.message().empty()) {
        return std::string(to_string(status.code()));
    }
    return std::string(to_string(status.code())) + ": " + status.message();
}

}  // namespace rookie::base
