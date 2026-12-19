#pragma once

#include <cstddef>
#include <optional>
#include <span>
#include <string_view>

namespace rookie::base {

// Generic enum reflection facade. Implementations live inside the static library (or in the
// including translation unit when using enum_name_magic.h) so that public headers never expose
// the third-party reflection backend.
//
// Base enumerators (ErrorCode, LogLevel) are instantiated by the library. To enable another
// enumerator, include "reflect/detail/enum_name_magic.h" in exactly one .cpp and add:
//     ROOKIE_BASE_INSTANTIATE_ENUM_NAME(MyEnum);

template <typename E>
[[nodiscard]] std::string_view enum_name(E value) noexcept;

template <typename E>
[[nodiscard]] std::optional<E> parse_enum(std::string_view name) noexcept;

// Out-parameter form: returns false and leaves |out| unchanged when |name| is unknown.
template <typename E>
[[nodiscard]] bool parse_enum(std::string_view name, E& out) noexcept;

template <typename E>
[[nodiscard]] std::size_t enum_count() noexcept;

// All enumerator names in declaration order; valid for the lifetime of the process.
template <typename E>
[[nodiscard]] std::span<const std::string_view> enum_names() noexcept;

}  // namespace rookie::base
