#include "math/math_utils.h"

#include <gtest/gtest.h>

#include <limits>

namespace rookie::base {
namespace {

TEST(MathUtilsTest, AngleConversion) {
    EXPECT_TRUE(nearly_equal(deg_to_rad(180.0f), kPi, 1.0e-5f));
    EXPECT_TRUE(nearly_equal(rad_to_deg(kHalfPi), 90.0f, 1.0e-4f));
    EXPECT_FLOAT_EQ(deg_to_rad(0.0f), 0.0f);
}

TEST(MathUtilsTest, ClampAndSaturate) {
    EXPECT_EQ(clamp(5, 0, 10), 5);
    EXPECT_EQ(clamp(-1, 0, 10), 0);
    EXPECT_EQ(clamp(11, 0, 10), 10);
    EXPECT_EQ(clamp(2, 5, 5), 5);
    EXPECT_FLOAT_EQ(saturate(1.5f), 1.0f);
    EXPECT_FLOAT_EQ(saturate(-0.5f), 0.0f);
    EXPECT_FLOAT_EQ(saturate(0.25f), 0.25f);
}

TEST(MathUtilsTest, LerpAndInverseLerp) {
    EXPECT_FLOAT_EQ(lerp(10.0f, 20.0f, 0.25f), 12.5f);
    EXPECT_FLOAT_EQ(lerp(-1.0f, 1.0f, 0.5f), 0.0f);
    EXPECT_FLOAT_EQ(inverse_lerp(10.0f, 20.0f, 12.5f), 0.25f);
    EXPECT_FLOAT_EQ(inverse_lerp(1.0f, 1.0f, 5.0f), 0.0f);
}

TEST(MathUtilsTest, NearlyEqualAndFinite) {
    EXPECT_TRUE(nearly_equal(1.0f, 1.0f));
    EXPECT_TRUE(nearly_equal(1.0f, 1.000001f));
    EXPECT_FALSE(nearly_equal(1.0f, 1.1f));
    EXPECT_TRUE(nearly_equal(0.0f, 1.0e-7f, 1.0e-6f, 0.0f));
    EXPECT_TRUE(nearly_equal(1000.0f, 1000.5f, 0.0f, 1.0e-3f));
    EXPECT_FALSE(nearly_equal(1000.0f, 1002.0f, 0.0f, 1.0e-3f));
    EXPECT_TRUE(nearly_equal(std::numeric_limits<float>::infinity(),
                             std::numeric_limits<float>::infinity()));
    EXPECT_FALSE(nearly_equal(std::numeric_limits<float>::infinity(),
                              -std::numeric_limits<float>::infinity()));
    EXPECT_FALSE(nearly_equal(std::numeric_limits<float>::quiet_NaN(), 0.0f));
    EXPECT_FALSE(nearly_equal(std::numeric_limits<float>::quiet_NaN(),
                              std::numeric_limits<float>::quiet_NaN()));
    EXPECT_TRUE(is_finite(1.0f));
    EXPECT_FALSE(is_finite(std::numeric_limits<float>::infinity()));
    EXPECT_FALSE(is_finite(std::numeric_limits<float>::quiet_NaN()));
}

TEST(MathUtilsTest, NearlyEqualSupportsDouble) {
    EXPECT_TRUE(nearly_equal(1.0, 1.0 + 1.0e-12));
    EXPECT_FALSE(nearly_equal(1.0, 1.0 + 1.0e-3));
    EXPECT_TRUE(nearly_equal(-3.5, -3.5, 0.0, 0.0));
    EXPECT_TRUE(nearly_equal(1000.0, 1000.5, 0.0, 1.0e-3));
    EXPECT_FALSE(nearly_equal(1000.0, 1002.0, 0.0, 1.0e-3));
    EXPECT_TRUE(nearly_equal(std::numeric_limits<double>::infinity(),
                             std::numeric_limits<double>::infinity()));
    EXPECT_FALSE(nearly_equal(std::numeric_limits<double>::quiet_NaN(), 0.0));
    EXPECT_TRUE(is_finite(0.5));
    EXPECT_FALSE(is_finite(std::numeric_limits<double>::infinity()));
}

}  // namespace
}  // namespace rookie::base
