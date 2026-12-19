#pragma once

#include <cstddef>
#include <cstdint>
#include <filesystem>
#include <span>
#include <string>
#include <string_view>
#include <vector>

#include "error/result.h"
#include "error/status.h"

namespace rookie::base {

[[nodiscard]] Result<std::string> read_file(const std::filesystem::path& path);
[[nodiscard]] Result<std::vector<std::byte>> read_file_bytes(const std::filesystem::path& path);

// Creates missing parent directories before writing.
Status write_file(const std::filesystem::path& path, std::string_view content);
Status write_file_bytes(const std::filesystem::path& path, std::span<const std::byte> data);
Status append_file(const std::filesystem::path& path, std::string_view content);

[[nodiscard]] bool file_exists(const std::filesystem::path& path) noexcept;
[[nodiscard]] bool directory_exists(const std::filesystem::path& path) noexcept;
[[nodiscard]] Result<std::uintmax_t> file_size_of(const std::filesystem::path& path);

Status ensure_directory(const std::filesystem::path& path);
Status remove_file(const std::filesystem::path& path);
Status remove_directory(const std::filesystem::path& path, bool recursive = false);
Status copy_file_to(const std::filesystem::path& source,
                    const std::filesystem::path& destination, bool overwrite = true);
Status rename_path(const std::filesystem::path& from, const std::filesystem::path& to);

[[nodiscard]] Result<std::vector<std::filesystem::path>> list_directory(
    const std::filesystem::path& path);
[[nodiscard]] Result<std::filesystem::path> current_directory();
[[nodiscard]] Result<std::filesystem::path> temp_directory();
[[nodiscard]] bool path_exists(const std::filesystem::path& path) noexcept;

}  // namespace rookie::base
