#include "math/vec.h"

#include <gtest/gtest.h>

namespace rookie::base {
namespace {

TEST(VecTest, Vec2Arithmetic) {
    const Vec2 a{1.0f, 2.0f};
    const Vec2 b{3.0f, 4.0f};
    EXPECT_EQ(a + b, (Vec2{4.0f, 6.0f}));
    EXPECT_EQ(b - a, (Vec2{2.0f, 2.0f}));
    EXPECT_EQ(-a, (Vec2{-1.0f, -2.0f}));
    EXPECT_EQ(a * 2.0f, (Vec2{2.0f, 4.0f}));
    EXPECT_EQ(2.0f * a, (Vec2{2.0f, 4.0f}));
    EXPECT_EQ(b / 2.0f, (Vec2{1.5f, 2.0f}));

    Vec2 c = a;
    c += b;
    EXPECT_EQ(c, (Vec2{4.0f, 6.0f}));
    c -= a;
    EXPECT_EQ(c, b);
    c *= 2.0f;
    EXPECT_EQ(c, (Vec2{6.0f, 8.0f}));
    c /= 2.0f;
    EXPECT_EQ(c, b);
}

TEST(VecTest, Vec2Geometry) {
    const Vec2 a{3.0f, 4.0f};
    EXPECT_FLOAT_EQ(dot(a, a), 25.0f);
    EXPECT_FLOAT_EQ(length_squared(a), 25.0f);
    EXPECT_FLOAT_EQ(length(a), 5.0f);
    EXPECT_TRUE(nearly_equal(normalized(a), Vec2{0.6f, 0.8f}));
    EXPECT_EQ(normalized(Vec2{}), Vec2{});
    EXPECT_TRUE(nearly_equal(Vec2{1.0f, 2.0f}, Vec2{1.0f, 2.0f + 1.0e-7f}));
}

TEST(VecTest, Vec3ArithmeticAndCross) {
    const Vec3 a{1.0f, 0.0f, 0.0f};
    const Vec3 b{0.0f, 1.0f, 0.0f};
    EXPECT_EQ(cross(a, b), (Vec3{0.0f, 0.0f, 1.0f}));
    EXPECT_EQ(cross(b, a), (Vec3{0.0f, 0.0f, -1.0f}));
    EXPECT_FLOAT_EQ(dot(a, b), 0.0f);
    EXPECT_TRUE(nearly_equal(normalized(Vec3{0.0f, 3.0f, 4.0f}), Vec3{0.0f, 0.6f, 0.8f}));
    EXPECT_FLOAT_EQ(length(Vec3{2.0f, 3.0f, 6.0f}), 7.0f);

    Vec3 c{1.0f, 2.0f, 3.0f};
    c = c + Vec3{1.0f, 1.0f, 1.0f};
    EXPECT_EQ(c, (Vec3{2.0f, 3.0f, 4.0f}));
    c -= Vec3{1.0f, 1.0f, 1.0f};
    c *= 2.0f;
    c /= 2.0f;
    EXPECT_EQ(c, (Vec3{1.0f, 2.0f, 3.0f}));
}

TEST(VecTest, Vec4Arithmetic) {
    const Vec4 a{1.0f, 2.0f, 3.0f, 4.0f};
    const Vec4 b{1.0f, 1.0f, 1.0f, 1.0f};
    EXPECT_EQ(a + b, (Vec4{2.0f, 3.0f, 4.0f, 5.0f}));
    EXPECT_EQ(a - b, (Vec4{0.0f, 1.0f, 2.0f, 3.0f}));
    EXPECT_EQ(a * 2.0f, (Vec4{2.0f, 4.0f, 6.0f, 8.0f}));
    EXPECT_FLOAT_EQ(dot(a, b), 10.0f);
    EXPECT_FLOAT_EQ(length_squared(a), 30.0f);
    EXPECT_TRUE(nearly_equal(normalized(Vec4{0.0f, 0.0f, 0.0f, 5.0f}),
                             Vec4{0.0f, 0.0f, 0.0f, 1.0f}));
    EXPECT_EQ(normalized(Vec4{}), Vec4{});
}

}  // namespace
}  // namespace rookie::base
