#include "math/rect.h"

#include <gtest/gtest.h>

namespace rookie::base {
namespace {

TEST(RectTest, EdgesAndCenter) {
    const Rect rect{10.0f, 20.0f, 100.0f, 50.0f};
    EXPECT_FLOAT_EQ(rect.left(), 10.0f);
    EXPECT_FLOAT_EQ(rect.top(), 20.0f);
    EXPECT_FLOAT_EQ(rect.right(), 110.0f);
    EXPECT_FLOAT_EQ(rect.bottom(), 70.0f);
    EXPECT_FLOAT_EQ(rect.area(), 5000.0f);
    EXPECT_TRUE(nearly_equal(rect.center(), Vec2{60.0f, 45.0f}));
    EXPECT_FALSE(rect.empty());
}

TEST(RectTest, EmptyRects) {
    EXPECT_TRUE((Rect{}).empty());
    EXPECT_TRUE((Rect{0.0f, 0.0f, 0.0f, 10.0f}).empty());
    EXPECT_TRUE((Rect{0.0f, 0.0f, 10.0f, -1.0f}).empty());
    EXPECT_FLOAT_EQ((Rect{0.0f, 0.0f, 10.0f, 0.0f}).area(), 0.0f);
}

TEST(RectTest, FromEdges) {
    const Rect rect = Rect::from_edges(1.0f, 2.0f, 11.0f, 22.0f);
    EXPECT_EQ(rect, (Rect{1.0f, 2.0f, 10.0f, 20.0f}));
}

TEST(RectTest, ContainsPointAndRect) {
    const Rect rect{0.0f, 0.0f, 100.0f, 100.0f};
    EXPECT_TRUE(rect.contains(Vec2{50.0f, 50.0f}));
    EXPECT_TRUE(rect.contains(Vec2{0.0f, 0.0f}));
    EXPECT_TRUE(rect.contains(Vec2{100.0f, 100.0f}));
    EXPECT_FALSE(rect.contains(Vec2{-1.0f, 50.0f}));
    EXPECT_FALSE(rect.contains(Vec2{101.0f, 50.0f}));

    EXPECT_TRUE(rect.contains(Rect{10.0f, 10.0f, 20.0f, 20.0f}));
    EXPECT_FALSE(rect.contains(Rect{90.0f, 10.0f, 20.0f, 20.0f}));
    EXPECT_FALSE((Rect{}).contains(Vec2{0.0f, 0.0f}));
}

TEST(RectTest, Intersects) {
    const Rect a{0.0f, 0.0f, 10.0f, 10.0f};
    EXPECT_TRUE(a.intersects(Rect{5.0f, 5.0f, 10.0f, 10.0f}));
    EXPECT_TRUE(a.intersects(Rect{-5.0f, -5.0f, 20.0f, 20.0f}));
    EXPECT_FALSE(a.intersects(Rect{10.0f, 0.0f, 5.0f, 10.0f}));
    EXPECT_FALSE(a.intersects(Rect{20.0f, 20.0f, 5.0f, 5.0f}));
    EXPECT_FALSE(a.intersects(Rect{}));
}

TEST(RectTest, NearlyEqual) {
    EXPECT_TRUE(nearly_equal(Rect{1.0f, 2.0f, 3.0f, 4.0f}, Rect{1.0f, 2.0f, 3.0f, 4.0f}));
    EXPECT_FALSE(nearly_equal(Rect{1.0f, 2.0f, 3.0f, 4.0f}, Rect{1.0f, 2.0f, 3.0f, 4.1f}));
}

}  // namespace
}  // namespace rookie::base
