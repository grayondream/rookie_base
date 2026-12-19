#include "error/status.h"

#include <gtest/gtest.h>

namespace rookie::base {
namespace {

TEST(StatusTest, DefaultConstructedIsOk) {
    const Status status;
    EXPECT_TRUE(status.ok());
    EXPECT_EQ(status.code(), ErrorCode::kOk);
    EXPECT_TRUE(status.message().empty());
    EXPECT_EQ(to_string(status), "ok");
}

TEST(StatusTest, ErrorCarriesCodeAndMessage) {
    const auto status = Status::error(ErrorCode::kNotFound, "missing file");
    EXPECT_FALSE(status.ok());
    EXPECT_EQ(status.code(), ErrorCode::kNotFound);
    EXPECT_EQ(status.message(), "missing file");
    EXPECT_EQ(to_string(status), "not_found: missing file");
}

TEST(StatusTest, OkCodeNormalizesToSuccess) {
    const auto status = Status::error(ErrorCode::kOk, "ignored");
    EXPECT_TRUE(status.ok());
    EXPECT_EQ(to_string(status), "ok");
}

TEST(StatusTest, FormattedError) {
    const auto status = Status::errorf(ErrorCode::kIoError, "failed to open '{}' ({})", "a.txt", 5);
    EXPECT_FALSE(status.ok());
    EXPECT_EQ(status.code(), ErrorCode::kIoError);
    EXPECT_EQ(status.message(), "failed to open 'a.txt' (5)");
}

TEST(StatusTest, ErrorCodeToString) {
    EXPECT_EQ(to_string(ErrorCode::kInvalidArgument), "invalid_argument");
    EXPECT_EQ(to_string(ErrorCode::kOutOfRange), "out_of_range");
    EXPECT_EQ(to_string(ErrorCode::kShapeMismatch), "shape_mismatch");
    EXPECT_EQ(to_string(ErrorCode::kIoError), "io_error");
    EXPECT_EQ(to_string(ErrorCode::kInternal), "internal");
}

}  // namespace
}  // namespace rookie::base
