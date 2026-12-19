#include "fs/file.h"

#include <gtest/gtest.h>

#include <cstddef>
#include <filesystem>
#include <string>
#include <vector>

namespace rookie::base {
namespace {

std::filesystem::path temp_dir() {
    auto dir = std::filesystem::temp_directory_path() / "rookie_base_file_test";
    std::error_code error;
    std::filesystem::remove_all(dir, error);
    std::filesystem::create_directories(dir, error);
    return dir;
}

TEST(FileTest, WriteReadAppend) {
    const auto dir = temp_dir();
    const auto path = dir / "nested" / "sample.txt";

    ASSERT_TRUE(write_file(path, "hello").ok());
    EXPECT_TRUE(file_exists(path));
    EXPECT_FALSE(directory_exists(path));
    EXPECT_TRUE(directory_exists(dir / "nested"));

    auto content = read_file(path);
    ASSERT_TRUE(content.ok());
    EXPECT_EQ(content.value(), "hello");

    ASSERT_TRUE(append_file(path, " world").ok());
    content = read_file(path);
    ASSERT_TRUE(content.ok());
    EXPECT_EQ(content.value(), "hello world");

    auto size = file_size_of(path);
    ASSERT_TRUE(size.ok());
    EXPECT_EQ(size.value(), 11u);

    ASSERT_TRUE(remove_file(path).ok());
    EXPECT_FALSE(file_exists(path));

    std::error_code error;
    std::filesystem::remove_all(dir, error);
}

TEST(FileTest, BinaryRoundTrip) {
    const auto dir = temp_dir();
    const auto path = dir / "bytes.bin";
    const std::vector<std::byte> data{std::byte{0x00}, std::byte{0x7f}, std::byte{0xff}};

    ASSERT_TRUE(write_file_bytes(path, data).ok());
    auto read_back = read_file_bytes(path);
    ASSERT_TRUE(read_back.ok());
    EXPECT_EQ(read_back.value(), data);

    std::error_code error;
    std::filesystem::remove_all(dir, error);
}

TEST(FileTest, ErrorPaths) {
    auto missing = read_file(std::filesystem::path{});
    ASSERT_FALSE(missing.ok());
    EXPECT_EQ(missing.status().code(), ErrorCode::kInvalidArgument);

    auto not_found = read_file("/definitely/not/here/rookie_base.txt");
    ASSERT_FALSE(not_found.ok());
    EXPECT_EQ(not_found.status().code(), ErrorCode::kNotFound);
    EXPECT_FALSE(not_found.status().message().empty());

    auto remove_missing = remove_file("/definitely/not/here/rookie_base.txt");
    ASSERT_FALSE(remove_missing.ok());
    EXPECT_EQ(remove_missing.code(), ErrorCode::kNotFound);

    EXPECT_FALSE(file_exists(""));
    EXPECT_FALSE(directory_exists(""));
}

TEST(FileTest, CopyRenameAndRemoveDirectory) {
    const auto dir = temp_dir();
    const auto source = dir / "source.txt";
    const auto copied = dir / "nested" / "copy.txt";
    const auto renamed = dir / "renamed.txt";
    ASSERT_TRUE(write_file(source, "payload").ok());

    ASSERT_TRUE(copy_file_to(source, copied).ok());
    auto copied_content = read_file(copied);
    ASSERT_TRUE(copied_content.ok());
    EXPECT_EQ(copied_content.value(), "payload");

    const auto no_overwrite = copy_file_to(source, copied, false);
    ASSERT_FALSE(no_overwrite.ok());
    EXPECT_EQ(no_overwrite.code(), ErrorCode::kAlreadyExists);
    ASSERT_TRUE(copy_file_to(source, copied, true).ok());

    ASSERT_TRUE(rename_path(source, renamed).ok());
    EXPECT_FALSE(file_exists(source));
    EXPECT_TRUE(file_exists(renamed));
    auto renamed_content = read_file(renamed);
    ASSERT_TRUE(renamed_content.ok());
    EXPECT_EQ(renamed_content.value(), "payload");

    const auto missing = copy_file_to(dir / "missing.txt", dir / "out.txt");
    ASSERT_FALSE(missing.ok());
    EXPECT_EQ(missing.code(), ErrorCode::kNotFound);

    const auto rename_missing = rename_path(dir / "missing.txt", dir / "out.txt");
    ASSERT_FALSE(rename_missing.ok());
    EXPECT_EQ(rename_missing.code(), ErrorCode::kNotFound);

    const auto non_recursive = remove_directory(dir / "nested", false);
    ASSERT_FALSE(non_recursive.ok());
    EXPECT_TRUE(directory_exists(dir / "nested"));

    ASSERT_TRUE(remove_directory(dir / "nested", true).ok());
    EXPECT_FALSE(directory_exists(dir / "nested"));

    const auto remove_missing = remove_directory(dir / "nested", true);
    ASSERT_FALSE(remove_missing.ok());
    EXPECT_EQ(remove_missing.code(), ErrorCode::kNotFound);

    std::error_code error;
    std::filesystem::remove_all(dir, error);
}

TEST(FileTest, ListsDirectoryEntriesSorted) {
    const auto dir = temp_dir();
    ASSERT_TRUE(write_file(dir / "b.txt", "b").ok());
    ASSERT_TRUE(write_file(dir / "a.txt", "a").ok());
    ASSERT_TRUE(ensure_directory(dir / "sub").ok());

    auto entries = list_directory(dir);
    ASSERT_TRUE(entries.ok()) << to_string(entries.status());
    ASSERT_EQ(entries.value().size(), 3U);
    EXPECT_EQ(entries.value()[0].filename().string(), "a.txt");
    EXPECT_EQ(entries.value()[1].filename().string(), "b.txt");
    EXPECT_EQ(entries.value()[2].filename().string(), "sub");

    const auto missing = list_directory(dir / "nope");
    ASSERT_FALSE(missing.ok());
    EXPECT_EQ(missing.status().code(), ErrorCode::kNotFound);

    const auto not_directory = list_directory(dir / "a.txt");
    ASSERT_FALSE(not_directory.ok());
    EXPECT_EQ(not_directory.status().code(), ErrorCode::kInvalidArgument);

    const auto empty = list_directory(std::filesystem::path{});
    ASSERT_FALSE(empty.ok());
    EXPECT_EQ(empty.status().code(), ErrorCode::kInvalidArgument);

    std::error_code error;
    std::filesystem::remove_all(dir, error);
}

TEST(FileTest, CurrentTempAndExists) {
    auto current = current_directory();
    ASSERT_TRUE(current.ok());
    EXPECT_FALSE(current.value().empty());

    auto temp = temp_directory();
    ASSERT_TRUE(temp.ok());
    EXPECT_FALSE(temp.value().empty());

    const auto dir = temp_dir();
    const auto file = dir / "exists.txt";
    ASSERT_TRUE(write_file(file, "x").ok());
    EXPECT_TRUE(path_exists(file));
    EXPECT_TRUE(path_exists(dir));
    EXPECT_FALSE(path_exists(dir / "missing.txt"));
    EXPECT_FALSE(path_exists(std::filesystem::path{}));

    std::error_code error;
    std::filesystem::remove_all(dir, error);
}

TEST(FileTest, CreateDirectories) {
    const auto dir = temp_dir();
    const auto nested = dir / "a" / "b" / "c";
    ASSERT_TRUE(ensure_directory(nested).ok());
    EXPECT_TRUE(directory_exists(nested));
    EXPECT_TRUE(ensure_directory(nested).ok());

    auto invalid = ensure_directory("");
    ASSERT_FALSE(invalid.ok());
    EXPECT_EQ(invalid.code(), ErrorCode::kInvalidArgument);

    std::error_code error;
    std::filesystem::remove_all(dir, error);
}

}  // namespace
}  // namespace rookie::base
