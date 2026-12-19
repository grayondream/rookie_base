#pragma once

#include "math/math_utils.h"
#include "math/vec.h"

namespace rookie::base {

// Axis-aligned rectangle in pixel coordinates; y grows downward (top edge has smaller y).
struct Rect {
    float x{0.0f};
    float y{0.0f};
    float width{0.0f};
    float height{0.0f};

    [[nodiscard]] constexpr float left() const noexcept { return x; }
    [[nodiscard]] constexpr float top() const noexcept { return y; }
    [[nodiscard]] constexpr float right() const noexcept { return x + width; }
    [[nodiscard]] constexpr float bottom() const noexcept { return y + height; }
    [[nodiscard]] constexpr float area() const noexcept {
        return empty() ? 0.0f : width * height;
    }
    [[nodiscard]] constexpr bool empty() const noexcept { return width <= 0.0f || height <= 0.0f; }
    [[nodiscard]] constexpr Vec2 center() const noexcept {
        return {x + width * 0.5f, y + height * 0.5f};
    }

    [[nodiscard]] constexpr bool contains(Vec2 point) const noexcept {
        return !empty() && point.x >= left() && point.x <= right() && point.y >= top() &&
               point.y <= bottom();
    }

    [[nodiscard]] constexpr bool contains(const Rect& other) const noexcept {
        return !empty() && !other.empty() && other.left() >= left() && other.right() <= right() &&
               other.top() >= top() && other.bottom() <= bottom();
    }

    // Touching edges do not count as intersection.
    [[nodiscard]] constexpr bool intersects(const Rect& other) const noexcept {
        return !empty() && !other.empty() && left() < other.right() && other.left() < right() &&
               top() < other.bottom() && other.top() < bottom();
    }

    [[nodiscard]] static constexpr Rect from_edges(float left, float top, float right,
                                                   float bottom) noexcept {
        return {left, top, right - left, bottom - top};
    }

    [[nodiscard]] constexpr bool operator==(const Rect&) const = default;
};

[[nodiscard]] inline bool nearly_equal(const Rect& lhs, const Rect& rhs,
                                       float epsilon = kDefaultEpsilon) noexcept {
    return nearly_equal(lhs.x, rhs.x, epsilon) && nearly_equal(lhs.y, rhs.y, epsilon) &&
           nearly_equal(lhs.width, rhs.width, epsilon) &&
           nearly_equal(lhs.height, rhs.height, epsilon);
}

}  // namespace rookie::base
