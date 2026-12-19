#pragma once

// Implementation-only header: include this from a .cpp file, never from a public header.
// It is the only place magic_enum is visible; the public API stays in enum_name.h.

#include <magic_enum/magic_enum.hpp>

#include <cstddef>
#include <optional>
#include <span>
#include <string_view>

#include "reflect/enum_name.h"

namespace rookie::base {

template <typename E>
std::string_view enum_name(E value) noexcept {
    return magic_enum::enum_name(value);
}

template <typename E>
std::optional<E> parse_enum(std::string_view name) noexcept {
    return magic_enum::enum_cast<E>(name);
}

template <typename E>
bool parse_enum(std::string_view name, E& out) noexcept {
    const auto value = magic_enum::enum_cast<E>(name);
    if (!value.has_value()) {
        return false;
    }
    out = *value;
    return true;
}

template <typename E>
std::size_t enum_count() noexcept {
    return magic_enum::enum_count<E>();
}

template <typename E>
std::span<const std::string_view> enum_names() noexcept {
    static constexpr auto kNames = magic_enum::enum_names<E>();
    return {kNames.data(), kNames.size()};
}

}  // namespace rookie::base

#define ROOKIE_BASE_INSTANTIATE_ENUM_NAME(EnumType)                                            \
    template std::string_view rookie::base::enum_name<EnumType>(EnumType) noexcept;           \
    template std::optional<EnumType> rookie::base::parse_enum<EnumType>(                      \
        std::string_view) noexcept;                                                           \
    template bool rookie::base::parse_enum<EnumType>(std::string_view, EnumType&) noexcept;   \
    template std::size_t rookie::base::enum_count<EnumType>() noexcept;                       \
    template std::span<const std::string_view> rookie::base::enum_names<EnumType>() noexcept;
