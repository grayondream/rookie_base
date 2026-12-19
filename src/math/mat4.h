#pragma once

#include <array>
#include <cmath>
#include <cstddef>

#include "math/math_utils.h"
#include "math/vec.h"

namespace rookie::base {

// 4x4 float matrix stored column-major (same layout as OpenGL): data[column * 4 + row].
struct Mat4 {
    std::array<float, 16> data{};

    constexpr float& at(std::size_t row, std::size_t column) noexcept {
        return data[column * 4 + row];
    }

    [[nodiscard]] constexpr float at(std::size_t row, std::size_t column) const noexcept {
        return data[column * 4 + row];
    }

    [[nodiscard]] static constexpr Mat4 identity() noexcept {
        Mat4 result;
        result.at(0, 0) = 1.0f;
        result.at(1, 1) = 1.0f;
        result.at(2, 2) = 1.0f;
        result.at(3, 3) = 1.0f;
        return result;
    }

    [[nodiscard]] static constexpr Mat4 translation(Vec3 offset) noexcept {
        Mat4 result = identity();
        result.at(0, 3) = offset.x;
        result.at(1, 3) = offset.y;
        result.at(2, 3) = offset.z;
        return result;
    }

    [[nodiscard]] static constexpr Mat4 scaling(Vec3 scale) noexcept {
        Mat4 result;
        result.at(0, 0) = scale.x;
        result.at(1, 1) = scale.y;
        result.at(2, 2) = scale.z;
        result.at(3, 3) = 1.0f;
        return result;
    }

    [[nodiscard]] static constexpr Mat4 scaling(float scale) noexcept {
        return scaling(Vec3{scale, scale, scale});
    }

    [[nodiscard]] static inline Mat4 rotation_x(float radians) noexcept {
        const float c = std::cos(radians);
        const float s = std::sin(radians);
        Mat4 result = identity();
        result.at(1, 1) = c;
        result.at(1, 2) = -s;
        result.at(2, 1) = s;
        result.at(2, 2) = c;
        return result;
    }

    [[nodiscard]] static inline Mat4 rotation_y(float radians) noexcept {
        const float c = std::cos(radians);
        const float s = std::sin(radians);
        Mat4 result = identity();
        result.at(0, 0) = c;
        result.at(0, 2) = s;
        result.at(2, 0) = -s;
        result.at(2, 2) = c;
        return result;
    }

    [[nodiscard]] static inline Mat4 rotation_z(float radians) noexcept {
        const float c = std::cos(radians);
        const float s = std::sin(radians);
        Mat4 result = identity();
        result.at(0, 0) = c;
        result.at(0, 1) = -s;
        result.at(1, 0) = s;
        result.at(1, 1) = c;
        return result;
    }
};

[[nodiscard]] constexpr Mat4 operator*(const Mat4& lhs, const Mat4& rhs) noexcept {
    Mat4 result;
    for (std::size_t column = 0; column < 4; ++column) {
        for (std::size_t row = 0; row < 4; ++row) {
            float sum = 0.0f;
            for (std::size_t k = 0; k < 4; ++k) {
                sum += lhs.at(row, k) * rhs.at(k, column);
            }
            result.at(row, column) = sum;
        }
    }
    return result;
}

[[nodiscard]] constexpr Vec4 operator*(const Mat4& matrix, Vec4 vector) noexcept {
    return {
        matrix.at(0, 0) * vector.x + matrix.at(0, 1) * vector.y + matrix.at(0, 2) * vector.z +
            matrix.at(0, 3) * vector.w,
        matrix.at(1, 0) * vector.x + matrix.at(1, 1) * vector.y + matrix.at(1, 2) * vector.z +
            matrix.at(1, 3) * vector.w,
        matrix.at(2, 0) * vector.x + matrix.at(2, 1) * vector.y + matrix.at(2, 2) * vector.z +
            matrix.at(2, 3) * vector.w,
        matrix.at(3, 0) * vector.x + matrix.at(3, 1) * vector.y + matrix.at(3, 2) * vector.z +
            matrix.at(3, 3) * vector.w,
    };
}

[[nodiscard]] constexpr Vec3 transform_point(const Mat4& matrix, Vec3 point) noexcept {
    const Vec4 result = matrix * Vec4{point.x, point.y, point.z, 1.0f};
    if (result.w == 0.0f || result.w == 1.0f) {
        return {result.x, result.y, result.z};
    }
    return {result.x / result.w, result.y / result.w, result.z / result.w};
}

[[nodiscard]] constexpr Mat4 transpose(const Mat4& matrix) noexcept {
    Mat4 result;
    for (std::size_t column = 0; column < 4; ++column) {
        for (std::size_t row = 0; row < 4; ++row) {
            result.at(row, column) = matrix.at(column, row);
        }
    }
    return result;
}

[[nodiscard]] inline bool nearly_equal(const Mat4& lhs, const Mat4& rhs,
                                       float epsilon = kDefaultEpsilon) noexcept {
    for (std::size_t index = 0; index < lhs.data.size(); ++index) {
        if (!nearly_equal(lhs.data[index], rhs.data[index], epsilon)) {
            return false;
        }
    }
    return true;
}

}  // namespace rookie::base
