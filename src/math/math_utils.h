#pragma once

#include <cassert>
#include <concepts>
#include <cstddef>

namespace rookie::base {

inline constexpr float kPi = 3.14159265358979323846f;
inline constexpr float kTwoPi = 2.0f * kPi;
inline constexpr float kHalfPi = 0.5f * kPi;
inline constexpr float kDefaultEpsilon = 1.0e-5f;

[[nodiscard]] constexpr float deg_to_rad(float degrees) noexcept {
    return degrees * (kPi / 180.0f);
}

[[nodiscard]] constexpr float rad_to_deg(float radians) noexcept {
    return radians * (180.0f / kPi);
}

template <typename T>
[[nodiscard]] constexpr T clamp(T value, T low, T high) noexcept {
    assert(low <= high);
    return value < low ? low : (high < value ? high : value);
}

template <typename T>
[[nodiscard]] constexpr T saturate(T value) noexcept {
    return clamp(value, T{0}, T{1});
}

[[nodiscard]] constexpr float lerp(float a, float b, float t) noexcept {
    return a + (b - a) * t;
}

// Returns the parameter t in [0, 1] such that lerp(a, b, t) == value.
[[nodiscard]] constexpr float inverse_lerp(float a, float b, float value) noexcept {
    const float span = b - a;
    return span == 0.0f ? 0.0f : (value - a) / span;
}

namespace detail {

template <std::floating_point T>
[[nodiscard]] constexpr T abs_value(T value) noexcept {
    return value < T{0} ? -value : value;
}

template <std::floating_point T>
[[nodiscard]] constexpr T max_value(T lhs, T rhs) noexcept {
    return lhs > rhs ? lhs : rhs;
}

}  // namespace detail

template <std::floating_point T>
[[nodiscard]] constexpr bool is_finite(T value) noexcept {
    // Infinities and NaNs fail the self-subtraction test without pulling in <cmath>.
    return value - value == T{0};
}

template <std::floating_point T>
[[nodiscard]] constexpr bool nearly_equal(T lhs, T rhs,
                                          T atol = static_cast<T>(kDefaultEpsilon),
                                          T rtol = static_cast<T>(kDefaultEpsilon)) noexcept {
    assert(atol >= T{0});
    assert(rtol >= T{0});
    if (lhs == rhs) {
        return true;
    }
    if (!is_finite(lhs) || !is_finite(rhs)) {
        return false;
    }
    const T difference = detail::abs_value(lhs - rhs);
    const T scale = detail::max_value(detail::abs_value(lhs), detail::abs_value(rhs));
    return difference <= atol + rtol * scale;
}

}  // namespace rookie::base
