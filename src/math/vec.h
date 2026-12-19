#pragma once

#include <cmath>
#include <cstddef>

#include "math/math_utils.h"

namespace rookie::base {

struct Vec2 {
    float x{0.0f};
    float y{0.0f};

    [[nodiscard]] constexpr bool operator==(const Vec2&) const = default;
};

constexpr Vec2 operator+(Vec2 lhs, Vec2 rhs) noexcept { return {lhs.x + rhs.x, lhs.y + rhs.y}; }
constexpr Vec2 operator-(Vec2 lhs, Vec2 rhs) noexcept { return {lhs.x - rhs.x, lhs.y - rhs.y}; }
constexpr Vec2 operator-(Vec2 value) noexcept { return {-value.x, -value.y}; }
constexpr Vec2 operator*(Vec2 value, float scale) noexcept { return {value.x * scale, value.y * scale}; }
constexpr Vec2 operator*(float scale, Vec2 value) noexcept { return value * scale; }
constexpr Vec2 operator/(Vec2 value, float scale) noexcept { return {value.x / scale, value.y / scale}; }

constexpr Vec2& operator+=(Vec2& lhs, Vec2 rhs) noexcept {
    lhs.x += rhs.x;
    lhs.y += rhs.y;
    return lhs;
}

constexpr Vec2& operator-=(Vec2& lhs, Vec2 rhs) noexcept {
    lhs.x -= rhs.x;
    lhs.y -= rhs.y;
    return lhs;
}

constexpr Vec2& operator*=(Vec2& value, float scale) noexcept {
    value.x *= scale;
    value.y *= scale;
    return value;
}

constexpr Vec2& operator/=(Vec2& value, float scale) noexcept {
    value.x /= scale;
    value.y /= scale;
    return value;
}

[[nodiscard]] constexpr float dot(Vec2 lhs, Vec2 rhs) noexcept {
    return lhs.x * rhs.x + lhs.y * rhs.y;
}

[[nodiscard]] constexpr float length_squared(Vec2 value) noexcept {
    return dot(value, value);
}

[[nodiscard]] inline float length(Vec2 value) noexcept {
    return std::sqrt(length_squared(value));
}

[[nodiscard]] inline Vec2 normalized(Vec2 value) noexcept {
    const float len = length(value);
    return len > 0.0f ? value / len : Vec2{};
}

[[nodiscard]] inline bool nearly_equal(Vec2 lhs, Vec2 rhs, float epsilon = kDefaultEpsilon) noexcept {
    return nearly_equal(lhs.x, rhs.x, epsilon) && nearly_equal(lhs.y, rhs.y, epsilon);
}

struct Vec3 {
    float x{0.0f};
    float y{0.0f};
    float z{0.0f};

    [[nodiscard]] constexpr bool operator==(const Vec3&) const = default;
};

constexpr Vec3 operator+(Vec3 lhs, Vec3 rhs) noexcept {
    return {lhs.x + rhs.x, lhs.y + rhs.y, lhs.z + rhs.z};
}
constexpr Vec3 operator-(Vec3 lhs, Vec3 rhs) noexcept {
    return {lhs.x - rhs.x, lhs.y - rhs.y, lhs.z - rhs.z};
}
constexpr Vec3 operator-(Vec3 value) noexcept { return {-value.x, -value.y, -value.z}; }
constexpr Vec3 operator*(Vec3 value, float scale) noexcept {
    return {value.x * scale, value.y * scale, value.z * scale};
}
constexpr Vec3 operator*(float scale, Vec3 value) noexcept { return value * scale; }
constexpr Vec3 operator/(Vec3 value, float scale) noexcept {
    return {value.x / scale, value.y / scale, value.z / scale};
}

constexpr Vec3& operator+=(Vec3& lhs, Vec3 rhs) noexcept {
    lhs.x += rhs.x;
    lhs.y += rhs.y;
    lhs.z += rhs.z;
    return lhs;
}

constexpr Vec3& operator-=(Vec3& lhs, Vec3 rhs) noexcept {
    lhs.x -= rhs.x;
    lhs.y -= rhs.y;
    lhs.z -= rhs.z;
    return lhs;
}

constexpr Vec3& operator*=(Vec3& value, float scale) noexcept {
    value.x *= scale;
    value.y *= scale;
    value.z *= scale;
    return value;
}

constexpr Vec3& operator/=(Vec3& value, float scale) noexcept {
    value.x /= scale;
    value.y /= scale;
    value.z /= scale;
    return value;
}

[[nodiscard]] constexpr float dot(Vec3 lhs, Vec3 rhs) noexcept {
    return lhs.x * rhs.x + lhs.y * rhs.y + lhs.z * rhs.z;
}

[[nodiscard]] constexpr Vec3 cross(Vec3 lhs, Vec3 rhs) noexcept {
    return {lhs.y * rhs.z - lhs.z * rhs.y, lhs.z * rhs.x - lhs.x * rhs.z,
            lhs.x * rhs.y - lhs.y * rhs.x};
}

[[nodiscard]] constexpr float length_squared(Vec3 value) noexcept {
    return dot(value, value);
}

[[nodiscard]] inline float length(Vec3 value) noexcept {
    return std::sqrt(length_squared(value));
}

[[nodiscard]] inline Vec3 normalized(Vec3 value) noexcept {
    const float len = length(value);
    return len > 0.0f ? value / len : Vec3{};
}

[[nodiscard]] inline bool nearly_equal(Vec3 lhs, Vec3 rhs, float epsilon = kDefaultEpsilon) noexcept {
    return nearly_equal(lhs.x, rhs.x, epsilon) && nearly_equal(lhs.y, rhs.y, epsilon) &&
           nearly_equal(lhs.z, rhs.z, epsilon);
}

struct Vec4 {
    float x{0.0f};
    float y{0.0f};
    float z{0.0f};
    float w{0.0f};

    [[nodiscard]] constexpr bool operator==(const Vec4&) const = default;
};

constexpr Vec4 operator+(Vec4 lhs, Vec4 rhs) noexcept {
    return {lhs.x + rhs.x, lhs.y + rhs.y, lhs.z + rhs.z, lhs.w + rhs.w};
}
constexpr Vec4 operator-(Vec4 lhs, Vec4 rhs) noexcept {
    return {lhs.x - rhs.x, lhs.y - rhs.y, lhs.z - rhs.z, lhs.w - rhs.w};
}
constexpr Vec4 operator-(Vec4 value) noexcept {
    return {-value.x, -value.y, -value.z, -value.w};
}
constexpr Vec4 operator*(Vec4 value, float scale) noexcept {
    return {value.x * scale, value.y * scale, value.z * scale, value.w * scale};
}
constexpr Vec4 operator*(float scale, Vec4 value) noexcept { return value * scale; }
constexpr Vec4 operator/(Vec4 value, float scale) noexcept {
    return {value.x / scale, value.y / scale, value.z / scale, value.w / scale};
}

constexpr Vec4& operator+=(Vec4& lhs, Vec4 rhs) noexcept {
    lhs.x += rhs.x;
    lhs.y += rhs.y;
    lhs.z += rhs.z;
    lhs.w += rhs.w;
    return lhs;
}

constexpr Vec4& operator-=(Vec4& lhs, Vec4 rhs) noexcept {
    lhs.x -= rhs.x;
    lhs.y -= rhs.y;
    lhs.z -= rhs.z;
    lhs.w -= rhs.w;
    return lhs;
}

constexpr Vec4& operator*=(Vec4& value, float scale) noexcept {
    value.x *= scale;
    value.y *= scale;
    value.z *= scale;
    value.w *= scale;
    return value;
}

constexpr Vec4& operator/=(Vec4& value, float scale) noexcept {
    value.x /= scale;
    value.y /= scale;
    value.z /= scale;
    value.w /= scale;
    return value;
}

[[nodiscard]] constexpr float dot(Vec4 lhs, Vec4 rhs) noexcept {
    return lhs.x * rhs.x + lhs.y * rhs.y + lhs.z * rhs.z + lhs.w * rhs.w;
}

[[nodiscard]] constexpr float length_squared(Vec4 value) noexcept {
    return dot(value, value);
}

[[nodiscard]] inline float length(Vec4 value) noexcept {
    return std::sqrt(length_squared(value));
}

[[nodiscard]] inline Vec4 normalized(Vec4 value) noexcept {
    const float len = length(value);
    return len > 0.0f ? value / len : Vec4{};
}

[[nodiscard]] inline bool nearly_equal(Vec4 lhs, Vec4 rhs, float epsilon = kDefaultEpsilon) noexcept {
    return nearly_equal(lhs.x, rhs.x, epsilon) && nearly_equal(lhs.y, rhs.y, epsilon) &&
           nearly_equal(lhs.z, rhs.z, epsilon) && nearly_equal(lhs.w, rhs.w, epsilon);
}

}  // namespace rookie::base
