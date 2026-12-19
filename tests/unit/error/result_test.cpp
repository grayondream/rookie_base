#include "error/result.h"

#include <gtest/gtest.h>

#include <memory>
#include <string>

namespace rookie::base {
namespace {

Result<int> make_int(bool fail) {
    if (fail) {
        return Status::error(ErrorCode::kInvalidArgument, "bad int");
    }
    return 42;
}

TEST(ResultTest, HoldsValue) {
    const Result<int> result = make_int(false);
    ASSERT_TRUE(result.ok());
    EXPECT_EQ(result.value(), 42);
    EXPECT_EQ(result.status().code(), ErrorCode::kOk);
    EXPECT_EQ(*result, 42);
}

TEST(ResultTest, HoldsError) {
    const Result<int> result = make_int(true);
    ASSERT_FALSE(result.ok());
    EXPECT_EQ(result.status().code(), ErrorCode::kInvalidArgument);
    EXPECT_EQ(result.status().message(), "bad int");
}

TEST(ResultTest, ValueOr) {
    EXPECT_EQ(make_int(false).value_or(7), 42);
    EXPECT_EQ(make_int(true).value_or(7), 7);
}

TEST(ResultTest, MapTransformsValue) {
    auto result = make_int(false).map([](int value) { return value * 2; });
    ASSERT_TRUE(result.ok());
    EXPECT_EQ(result.value(), 84);

    auto failed = make_int(true).map([](int value) { return value * 2; });
    ASSERT_FALSE(failed.ok());
    EXPECT_EQ(failed.status().code(), ErrorCode::kInvalidArgument);
}

TEST(ResultTest, AndThenChains) {
    auto result = make_int(false)
                      .and_then([](int value) -> Result<std::string> {
                          return std::to_string(value);
                      })
                      .map([](const std::string& text) { return text + "!"; });
    ASSERT_TRUE(result.ok());
    EXPECT_EQ(result.value(), "42!");

    auto failed = make_int(true).and_then([](int value) -> Result<std::string> {
        return std::to_string(value);
    });
    ASSERT_FALSE(failed.ok());
    EXPECT_EQ(failed.status().message(), "bad int");
}

TEST(ResultTest, SupportsMoveOnlyValues) {
    Result<std::unique_ptr<int>> result(std::make_unique<int>(5));
    ASSERT_TRUE(result.ok());
    auto moved = std::move(result).map([](std::unique_ptr<int> value) { return *value; });
    ASSERT_TRUE(moved.ok());
    EXPECT_EQ(moved.value(), 5);
}

TEST(ResultTest, ErrorFromAndThenPropagatesCode) {
    Result<int> start = Status::error(ErrorCode::kOutOfRange, "range");
    auto chained = start.and_then([](int value) { return Result<int>(value + 1); });
    ASSERT_FALSE(chained.ok());
    EXPECT_EQ(chained.status().code(), ErrorCode::kOutOfRange);
}

}  // namespace
}  // namespace rookie::base
