#include "fs/file.h"

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <string>
#include <string_view>
#include <system_error>
#include <vector>

namespace rookie::base {
namespace {

Status validate_path(const std::filesystem::path& path) {
    if (path.empty()) {
        return Status::error(ErrorCode::kInvalidArgument, "path is empty");
    }
    return Status::success();
}

Status ensure_parent_directory(const std::filesystem::path& path) {
    const auto parent = path.parent_path();
    if (parent.empty()) {
        return Status::success();
    }
    std::error_code error;
    if (std::filesystem::is_directory(parent, error)) {
        return Status::success();
    }
    std::filesystem::create_directories(parent, error);
    if (error) {
        return Status::errorf(ErrorCode::kIoError, "failed to create directory '{}': {}",
                              parent.string(), error.message());
    }
    return Status::success();
}

Status open_error(const char* action, const std::filesystem::path& path) {
    std::error_code error;
    if (!std::filesystem::exists(path, error)) {
        return Status::errorf(ErrorCode::kNotFound, "{}: file does not exist: '{}'", action,
                              path.string());
    }
    return Status::errorf(ErrorCode::kIoError, "{}: failed to open '{}'", action, path.string());
}

}  // namespace

Result<std::string> read_file(const std::filesystem::path& path) {
    if (auto status = validate_path(path); !status.ok()) {
        return status;
    }

    std::ifstream stream(path, std::ios::binary);
    if (!stream) {
        return open_error("read_file", path);
    }

    std::string content((std::istreambuf_iterator<char>(stream)), std::istreambuf_iterator<char>());
    if (stream.bad()) {
        return Status::errorf(ErrorCode::kIoError, "read_file: failed while reading '{}'",
                              path.string());
    }
    return content;
}

Result<std::vector<std::byte>> read_file_bytes(const std::filesystem::path& path) {
    auto content = read_file(path);
    if (!content.ok()) {
        return content.status();
    }

    const auto& text = content.value();
    std::vector<std::byte> bytes;
    bytes.reserve(text.size());
    for (const char character : text) {
        bytes.push_back(static_cast<std::byte>(static_cast<unsigned char>(character)));
    }
    return bytes;
}

Status write_file(const std::filesystem::path& path, std::string_view content) {
    if (auto status = validate_path(path); !status.ok()) {
        return status;
    }
    if (auto status = ensure_parent_directory(path); !status.ok()) {
        return status;
    }

    std::ofstream stream(path, std::ios::binary | std::ios::trunc);
    if (!stream) {
        return open_error("write_file", path);
    }
    stream.write(content.data(), static_cast<std::streamsize>(content.size()));
    stream.flush();
    if (!stream) {
        return Status::errorf(ErrorCode::kIoError, "write_file: failed while writing '{}'",
                              path.string());
    }
    return Status::success();
}

Status write_file_bytes(const std::filesystem::path& path, std::span<const std::byte> data) {
    if (auto status = validate_path(path); !status.ok()) {
        return status;
    }
    if (auto status = ensure_parent_directory(path); !status.ok()) {
        return status;
    }

    std::ofstream stream(path, std::ios::binary | std::ios::trunc);
    if (!stream) {
        return open_error("write_file_bytes", path);
    }
    for (const auto byte : data) {
        const char character = static_cast<char>(std::to_integer<unsigned char>(byte));
        stream.put(character);
    }
    stream.flush();
    if (!stream) {
        return Status::errorf(ErrorCode::kIoError, "write_file_bytes: failed while writing '{}'",
                              path.string());
    }
    return Status::success();
}

Status append_file(const std::filesystem::path& path, std::string_view content) {
    if (auto status = validate_path(path); !status.ok()) {
        return status;
    }
    if (auto status = ensure_parent_directory(path); !status.ok()) {
        return status;
    }

    std::ofstream stream(path, std::ios::binary | std::ios::app);
    if (!stream) {
        return open_error("append_file", path);
    }
    stream.write(content.data(), static_cast<std::streamsize>(content.size()));
    stream.flush();
    if (!stream) {
        return Status::errorf(ErrorCode::kIoError, "append_file: failed while writing '{}'",
                              path.string());
    }
    return Status::success();
}

bool file_exists(const std::filesystem::path& path) noexcept {
    if (path.empty()) {
        return false;
    }
    std::error_code error;
    return std::filesystem::is_regular_file(path, error);
}

bool directory_exists(const std::filesystem::path& path) noexcept {
    if (path.empty()) {
        return false;
    }
    std::error_code error;
    return std::filesystem::is_directory(path, error);
}

Result<std::uintmax_t> file_size_of(const std::filesystem::path& path) {
    if (auto status = validate_path(path); !status.ok()) {
        return status;
    }
    std::error_code error;
    if (!std::filesystem::exists(path, error)) {
        return Status::errorf(ErrorCode::kNotFound, "file_size: file does not exist: '{}'",
                              path.string());
    }
    const auto size = std::filesystem::file_size(path, error);
    if (error) {
        return Status::errorf(ErrorCode::kIoError, "file_size: '{}': {}", path.string(),
                              error.message());
    }
    return size;
}

Status ensure_directory(const std::filesystem::path& path) {
    if (auto status = validate_path(path); !status.ok()) {
        return status;
    }
    std::error_code error;
    std::filesystem::create_directories(path, error);
    if (error) {
        return Status::errorf(ErrorCode::kIoError, "ensure_directory: '{}': {}", path.string(),
                              error.message());
    }
    return Status::success();
}

Status remove_file(const std::filesystem::path& path) {
    if (auto status = validate_path(path); !status.ok()) {
        return status;
    }
    std::error_code error;
    if (!std::filesystem::exists(path, error)) {
        return Status::errorf(ErrorCode::kNotFound, "remove_file: file does not exist: '{}'",
                              path.string());
    }
    if (!std::filesystem::remove(path, error)) {
        return Status::errorf(ErrorCode::kIoError, "remove_file: failed to remove '{}': {}",
                              path.string(), error.message());
    }
    return Status::success();
}

Status remove_directory(const std::filesystem::path& path, bool recursive) {
    if (auto status = validate_path(path); !status.ok()) {
        return status;
    }
    std::error_code error;
    if (!std::filesystem::exists(path, error)) {
        return Status::errorf(ErrorCode::kNotFound, "remove_directory: does not exist: '{}'",
                              path.string());
    }
    if (!std::filesystem::is_directory(path, error)) {
        return Status::errorf(ErrorCode::kInvalidArgument,
                              "remove_directory: not a directory: '{}'", path.string());
    }
    if (recursive) {
        std::filesystem::remove_all(path, error);
        if (error) {
            return Status::errorf(ErrorCode::kIoError,
                                  "remove_directory: failed to remove '{}': {}", path.string(),
                                  error.message());
        }
        return Status::success();
    }
    const bool removed = std::filesystem::remove(path, error);
    if (error) {
        return Status::errorf(ErrorCode::kIoError, "remove_directory: failed to remove '{}': {}",
                              path.string(), error.message());
    }
    if (!removed) {
        return Status::errorf(ErrorCode::kIoError,
                              "remove_directory: directory is not empty: '{}'", path.string());
    }
    return Status::success();
}

Status copy_file_to(const std::filesystem::path& source,
                    const std::filesystem::path& destination, bool overwrite) {
    if (auto status = validate_path(source); !status.ok()) {
        return status;
    }
    if (auto status = validate_path(destination); !status.ok()) {
        return status;
    }
    std::error_code error;
    if (!std::filesystem::exists(source, error)) {
        return Status::errorf(ErrorCode::kNotFound, "copy_file_to: source does not exist: '{}'",
                              source.string());
    }
    if (!std::filesystem::is_regular_file(source, error)) {
        return Status::errorf(ErrorCode::kInvalidArgument,
                              "copy_file_to: source is not a regular file: '{}'",
                              source.string());
    }
    if (auto status = ensure_parent_directory(destination); !status.ok()) {
        return status;
    }
    if (!overwrite && std::filesystem::exists(destination, error)) {
        return Status::errorf(ErrorCode::kAlreadyExists,
                              "copy_file_to: destination already exists: '{}'",
                              destination.string());
    }
    const auto options =
        overwrite ? std::filesystem::copy_options::overwrite_existing
                  : std::filesystem::copy_options::none;
    std::filesystem::copy_file(source, destination, options, error);
    if (error) {
        return Status::errorf(ErrorCode::kIoError, "copy_file_to: failed to copy '{}' to '{}': {}",
                              source.string(), destination.string(), error.message());
    }
    return Status::success();
}

Status rename_path(const std::filesystem::path& from, const std::filesystem::path& to) {
    if (auto status = validate_path(from); !status.ok()) {
        return status;
    }
    if (auto status = validate_path(to); !status.ok()) {
        return status;
    }
    std::error_code error;
    if (!std::filesystem::exists(from, error)) {
        return Status::errorf(ErrorCode::kNotFound, "rename_path: source does not exist: '{}'",
                              from.string());
    }
    if (auto status = ensure_parent_directory(to); !status.ok()) {
        return status;
    }
    std::filesystem::rename(from, to, error);
    if (error) {
        return Status::errorf(ErrorCode::kIoError, "rename_path: failed to rename '{}' to '{}': {}",
                              from.string(), to.string(), error.message());
    }
    return Status::success();
}

Result<std::vector<std::filesystem::path>> list_directory(const std::filesystem::path& path) {
    if (auto status = validate_path(path); !status.ok()) {
        return status;
    }
    std::error_code error;
    if (!std::filesystem::exists(path, error)) {
        return Status::errorf(ErrorCode::kNotFound, "list_directory: does not exist: '{}'",
                              path.string());
    }
    if (!std::filesystem::is_directory(path, error)) {
        return Status::errorf(ErrorCode::kInvalidArgument,
                              "list_directory: not a directory: '{}'", path.string());
    }

    std::vector<std::filesystem::path> entries;
    std::filesystem::directory_iterator iterator(path, error);
    if (error) {
        return Status::errorf(ErrorCode::kIoError, "list_directory: '{}': {}", path.string(),
                              error.message());
    }
    const std::filesystem::directory_iterator end;
    for (; !error && iterator != end; iterator.increment(error)) {
        entries.push_back(iterator->path());
    }
    if (error) {
        return Status::errorf(ErrorCode::kIoError, "list_directory: '{}': {}", path.string(),
                              error.message());
    }
    std::sort(entries.begin(), entries.end(),
              [](const std::filesystem::path& lhs, const std::filesystem::path& rhs) {
                  return lhs.generic_string() < rhs.generic_string();
              });
    return entries;
}

Result<std::filesystem::path> current_directory() {
    std::error_code error;
    const auto path = std::filesystem::current_path(error);
    if (error) {
        return Status::errorf(ErrorCode::kIoError, "current_directory: {}", error.message());
    }
    return path;
}

Result<std::filesystem::path> temp_directory() {
    std::error_code error;
    const auto path = std::filesystem::temp_directory_path(error);
    if (error) {
        return Status::errorf(ErrorCode::kIoError, "temp_directory: {}", error.message());
    }
    return path;
}

bool path_exists(const std::filesystem::path& path) noexcept {
    if (path.empty()) {
        return false;
    }
    std::error_code error;
    return std::filesystem::exists(path, error);
}

}  // namespace rookie::base
