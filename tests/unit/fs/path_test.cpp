#include "fs/path.h"

#include <gtest/gtest.h>

namespace rookie::base {
namespace {

TEST(PathTest, Normalizes) {
    EXPECT_EQ(normalize_path(""), "");
    EXPECT_EQ(normalize_path("a/b/../c"), "a/c");
    EXPECT_EQ(normalize_path("./a//b"), "a/b");
}

TEST(PathTest, Joins) {
    EXPECT_EQ(join_path("a", "b"), "a/b");
    EXPECT_EQ(join_path("", "b"), "b");
    EXPECT_EQ(join_path("a", ""), "a");
    EXPECT_EQ(join_path("a/b", "../c"), "a/c");
}

TEST(PathTest, Components) {
    EXPECT_EQ(parent_path("a/b/c.txt"), "a/b");
    EXPECT_EQ(filename("a/b/c.txt"), "c.txt");
    EXPECT_EQ(stem("a/b/c.txt"), "c");
    EXPECT_EQ(extension("a/b/c.txt"), ".txt");
    EXPECT_EQ(parent_path("c.txt"), "");
    EXPECT_EQ(extension("noext"), "");
}

TEST(PathTest, LowercaseExtension) {
    EXPECT_EQ(extension_lower("a/b/IMAGE.PNG"), ".png");
    EXPECT_EQ(extension_lower("a/b/Image.JpEg"), ".jpeg");
    EXPECT_EQ(extension_lower("a/b/noext"), "");
    EXPECT_EQ(extension_lower("dir.v1/file"), "");
}

TEST(PathTest, AbsoluteDetection) {
    EXPECT_TRUE(is_absolute_path("/tmp/x"));
    EXPECT_FALSE(is_absolute_path("tmp/x"));
    EXPECT_FALSE(is_absolute_path(""));
}

}  // namespace
}  // namespace rookie::base
