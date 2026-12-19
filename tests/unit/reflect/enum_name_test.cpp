#include "reflect/enum_name.h"

#include <gtest/gtest.h>

#include <optional>
#include <string_view>

#include "reflect/detail/enum_name_magic.h"
#include "log/log.h"
#include "error/status.h"

namespace rookie::base {
namespace {

enum class Color {
    kRed,
    kGreen,
    kBlue,
};

}  // namespace
}  // namespace rookie::base

namespace rookie::base {
ROOKIE_BASE_INSTANTIATE_ENUM_NAME(Color)
}

namespace rookie::base {
namespace {

TEST(EnumNameTest, NamesBaseEnums) {
    EXPECT_EQ(enum_name(ErrorCode::kOk), "kOk");
    EXPECT_EQ(enum_name(ErrorCode::kNotFound), "kNotFound");
    EXPECT_EQ(enum_name(LogLevel::kWarn), "kWarn");
    EXPECT_EQ(enum_count<ErrorCode>(), 12u);
}

TEST(EnumNameTest, ListsAllNamesInDeclarationOrder) {
    const auto names = enum_names<ErrorCode>();
    ASSERT_EQ(names.size(), enum_count<ErrorCode>());
    EXPECT_EQ(names.front(), "kOk");
    EXPECT_EQ(names[1], "kInvalidArgument");
    EXPECT_EQ(names[3], "kShapeMismatch");

    const auto colors = enum_names<Color>();
    ASSERT_EQ(colors.size(), 3u);
    EXPECT_EQ(colors[0], "kRed");
    EXPECT_EQ(colors[2], "kBlue");
}

TEST(EnumNameTest, ParseIntoOutParam) {
    ErrorCode code = ErrorCode::kOk;
    EXPECT_TRUE(parse_enum("kNotFound", code));
    EXPECT_EQ(code, ErrorCode::kNotFound);
    EXPECT_FALSE(parse_enum("does_not_exist", code));
    EXPECT_EQ(code, ErrorCode::kNotFound);

    LogLevel level = LogLevel::kInfo;
    EXPECT_TRUE(parse_enum("kWarn", level));
    EXPECT_EQ(level, LogLevel::kWarn);
    EXPECT_FALSE(parse_enum("", level));
    EXPECT_EQ(level, LogLevel::kWarn);

    Color color = Color::kRed;
    EXPECT_TRUE(parse_enum("kGreen", color));
    EXPECT_EQ(color, Color::kGreen);
}

TEST(EnumNameTest, ParsesKnownNames) {
    auto parsed = parse_enum<ErrorCode>("kTimeout");
    ASSERT_TRUE(parsed.has_value());
    EXPECT_EQ(*parsed, ErrorCode::kTimeout);

    auto level = parse_enum<LogLevel>("kOff");
    ASSERT_TRUE(level.has_value());
    EXPECT_EQ(*level, LogLevel::kOff);
}

TEST(EnumNameTest, RejectsUnknownNames) {
    EXPECT_FALSE(parse_enum<ErrorCode>("does_not_exist").has_value());
    EXPECT_FALSE(parse_enum<LogLevel>("").has_value());
}

TEST(EnumNameTest, SupportsUserEnumViaExplicitInstantiation) {
    EXPECT_EQ(enum_name(Color::kGreen), "kGreen");
    EXPECT_EQ(enum_count<Color>(), 3u);
    auto parsed = parse_enum<Color>("kBlue");
    ASSERT_TRUE(parsed.has_value());
    EXPECT_EQ(*parsed, Color::kBlue);
}

}  // namespace
}  // namespace rookie::base
