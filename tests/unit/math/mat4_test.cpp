#include "math/mat4.h"

#include <gtest/gtest.h>

#include <cstddef>

namespace rookie::base {
namespace {

TEST(Mat4Test, IdentityAndLayout) {
    const Mat4 identity = Mat4::identity();
    for (std::size_t row = 0; row < 4; ++row) {
        for (std::size_t column = 0; column < 4; ++column) {
            EXPECT_FLOAT_EQ(identity.at(row, column), row == column ? 1.0f : 0.0f);
        }
    }
    Mat4 custom;
    custom.at(1, 2) = 7.0f;
    EXPECT_FLOAT_EQ(custom.data[2 * 4 + 1], 7.0f);
}

TEST(Mat4Test, MultiplicationIsAssociativeWithIdentity) {
    const Mat4 identity = Mat4::identity();
    const Mat4 t = Mat4::translation({1.0f, 2.0f, 3.0f});
    const Mat4 s = Mat4::scaling({2.0f, 3.0f, 4.0f});
    EXPECT_TRUE(nearly_equal(t * identity, t));
    EXPECT_TRUE(nearly_equal(identity * t, t));
    EXPECT_TRUE(nearly_equal(t * s, t * s));
}

TEST(Mat4Test, TransformPoint) {
    const Mat4 t = Mat4::translation({1.0f, 2.0f, 3.0f});
    EXPECT_TRUE(nearly_equal(transform_point(t, {4.0f, 5.0f, 6.0f}), Vec3{5.0f, 7.0f, 9.0f}));

    const Mat4 s = Mat4::scaling({2.0f, 3.0f, 4.0f});
    EXPECT_TRUE(nearly_equal(transform_point(s, {1.0f, 2.0f, 3.0f}), Vec3{2.0f, 6.0f, 12.0f}));

    // Translation applies after scaling when composed as T * S.
    EXPECT_TRUE(nearly_equal(transform_point(t * s, {1.0f, 1.0f, 1.0f}),
                             Vec3{3.0f, 5.0f, 7.0f}));
}

TEST(Mat4Test, Rotations) {
    const Mat4 rx = Mat4::rotation_x(kHalfPi);
    EXPECT_TRUE(nearly_equal(transform_point(rx, {0.0f, 1.0f, 0.0f}), Vec3{0.0f, 0.0f, 1.0f}));

    const Mat4 ry = Mat4::rotation_y(kHalfPi);
    EXPECT_TRUE(nearly_equal(transform_point(ry, {0.0f, 0.0f, 1.0f}), Vec3{1.0f, 0.0f, 0.0f}));

    const Mat4 rz = Mat4::rotation_z(kHalfPi);
    EXPECT_TRUE(nearly_equal(transform_point(rz, {1.0f, 0.0f, 0.0f}), Vec3{0.0f, 1.0f, 0.0f}));
}

TEST(Mat4Test, TransposeAndVec4Multiply) {
    Mat4 matrix;
    matrix.at(0, 1) = 2.0f;
    matrix.at(1, 0) = 3.0f;
    const Mat4 transposed = transpose(matrix);
    EXPECT_FLOAT_EQ(transposed.at(1, 0), 2.0f);
    EXPECT_FLOAT_EQ(transposed.at(0, 1), 3.0f);
    EXPECT_TRUE(nearly_equal(transpose(transposed), matrix));

    const Vec4 product = Mat4::identity() * Vec4{1.0f, 2.0f, 3.0f, 4.0f};
    EXPECT_TRUE(nearly_equal(product, Vec4{1.0f, 2.0f, 3.0f, 4.0f}));
}

}  // namespace
}  // namespace rookie::base
