#pragma once

#include <filesystem>
#include <string>
#include <string_view>

namespace rookie::base {

// Path helpers return generic ("/") separators so logs and hashes are platform independent.
[[nodiscard]] inline std::string normalize_path(std::string_view path) {
    if (path.empty()) {
        return {};
    }
    return std::filesystem::path(path).lexically_normal().generic_string();
}

[[nodiscard]] inline std::string join_path(std::string_view base, std::string_view child) {
    if (base.empty()) {
        return normalize_path(child);
    }
    if (child.empty()) {
        return normalize_path(base);
    }
    return (std::filesystem::path(base) / std::filesystem::path(child))
        .lexically_normal()
        .generic_string();
}

[[nodiscard]] inline std::string parent_path(std::string_view path) {
    return std::filesystem::path(path).parent_path().generic_string();
}

[[nodiscard]] inline std::string filename(std::string_view path) {
    return std::filesystem::path(path).filename().string();
}

[[nodiscard]] inline std::string stem(std::string_view path) {
    return std::filesystem::path(path).stem().string();
}

[[nodiscard]] inline std::string extension(std::string_view path) {
    return std::filesystem::path(path).extension().string();
}

[[nodiscard]] inline std::string extension_lower(std::string_view path) {
    std::string result = extension(path);
    for (char& character : result) {
        if (character >= 'A' && character <= 'Z') {
            character = static_cast<char>(character - 'A' + 'a');
        }
    }
    return result;
}

[[nodiscard]] inline bool is_absolute_path(std::string_view path) {
    return std::filesystem::path(path).is_absolute();
}

}  // namespace rookie::base
