#include "fs/binary_reader.h"

#include <gtest/gtest.h>

#include <array>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <filesystem>
#include <string>
#include <system_error>
#include <vector>

#include "error/status.h"
#include "fs/file.h"
#include "math/math_utils.h"

namespace rookie::base {
namespace {

void append_unsigned(std::vector<std::byte>& out, std::uint64_t value, std::size_t byte_count) {
    for (std::size_t index = 0; index < byte_count; ++index) {
        out.push_back(static_cast<std::byte>(value & 0xFFU));
        value >>= 8U;
    }
}

struct TempFile {
    std::filesystem::path dir;
    std::filesystem::path path;
};

TempFile make_fixture_file() {
    TempFile fixture;
    fixture.dir = std::filesystem::temp_directory_path() / "rookie_base_binary_reader_test";
    std::error_code error;
    std::filesystem::remove_all(fixture.dir, error);
    std::filesystem::create_directories(fixture.dir, error);
    fixture.path = fixture.dir / "sample.bin";

    std::vector<std::byte> bytes;
    append_unsigned(bytes, 0xABU, 1);                    // offset 0: u8
    append_unsigned(bytes, 0x1234U, 2);                  // offset 1: u16
    append_unsigned(bytes, 0x89ABCDEFU, 4);              // offset 3: u32
    append_unsigned(bytes, 0xFFFFFFFEU, 4);              // offset 7: i32 = -2
    append_unsigned(bytes, 0xFFFFFFFFFFFFFFFDU, 8);      // offset 11: i64 = -3
    append_unsigned(bytes, 0x0102030405060708ULL, 8);    // offset 19: u64
    append_unsigned(bytes, std::bit_cast<std::uint32_t>(1.5F), 4);   // offset 27: f32
    append_unsigned(bytes, std::bit_cast<std::uint64_t>(2.5), 8);    // offset 31: f64
    append_unsigned(bytes, 'h', 1);                      // offset 39: "hi!"
    append_unsigned(bytes, 'i', 1);
    append_unsigned(bytes, '!', 1);
    append_unsigned(bytes, std::bit_cast<std::uint32_t>(1.0F), 4);   // offset 42: floats
    append_unsigned(bytes, std::bit_cast<std::uint32_t>(-2.0F), 4);
    EXPECT_EQ(bytes.size(), 50U);

    EXPECT_TRUE(write_file_bytes(fixture.path, bytes).ok());
    return fixture;
}

TEST(BinaryReaderTest, ReadsScalarsLittleEndian) {
    const auto fixture = make_fixture_file();

    auto reader = BinaryReader::open(fixture.path);
    ASSERT_TRUE(reader.ok()) << to_string(reader.status());
    EXPECT_EQ(reader->size(), 50U);
    EXPECT_EQ(reader->position(), 0U);
    EXPECT_EQ(reader->remaining(), 50U);

    const auto u8 = reader->read_u8();
    ASSERT_TRUE(u8.ok());
    EXPECT_EQ(u8.value(), 0xABU);
    const auto u16 = reader->read_u16();
    ASSERT_TRUE(u16.ok());
    EXPECT_EQ(u16.value(), 0x1234U);
    const auto u32 = reader->read_u32();
    ASSERT_TRUE(u32.ok());
    EXPECT_EQ(u32.value(), 0x89ABCDEFU);
    const auto i32 = reader->read_i32();
    ASSERT_TRUE(i32.ok());
    EXPECT_EQ(i32.value(), -2);
    const auto i64 = reader->read_i64();
    ASSERT_TRUE(i64.ok());
    EXPECT_EQ(i64.value(), -3);
    const auto u64 = reader->read_u64();
    ASSERT_TRUE(u64.ok());
    EXPECT_EQ(u64.value(), 0x0102030405060708ULL);
    const auto f32 = reader->read_f32();
    ASSERT_TRUE(f32.ok());
    EXPECT_FLOAT_EQ(f32.value(), 1.5F);
    const auto f64 = reader->read_f64();
    ASSERT_TRUE(f64.ok());
    EXPECT_DOUBLE_EQ(f64.value(), 2.5);

    EXPECT_EQ(reader->position(), 39U);
    EXPECT_EQ(reader->remaining(), 11U);

    std::error_code error;
    std::filesystem::remove_all(fixture.dir, error);
}

TEST(BinaryReaderTest, ReadsStringBytesAndFloats) {
    const auto fixture = make_fixture_file();

    auto reader = BinaryReader::open(fixture.path);
    ASSERT_TRUE(reader.ok());
    ASSERT_TRUE(reader->skip(39).ok());

    const auto text = reader->read_string(3);
    ASSERT_TRUE(text.ok());
    EXPECT_EQ(text.value(), "hi!");

    const auto exact_bytes = reader->read_bytes(4);
    ASSERT_TRUE(exact_bytes.ok());
    EXPECT_EQ(exact_bytes.value().size(), 4U);
    EXPECT_EQ(std::to_integer<unsigned>(exact_bytes.value()[0]), 0U);
    EXPECT_EQ(std::to_integer<unsigned>(exact_bytes.value()[2]), 0x80U);
    EXPECT_EQ(std::to_integer<unsigned>(exact_bytes.value()[3]), 0x3FU);

    std::array<std::byte, 4> tail{};
    ASSERT_TRUE(reader->read_exact(tail).ok());
    EXPECT_EQ(reader->position(), 50U);
    EXPECT_EQ(reader->remaining(), 0U);

    ASSERT_TRUE(reader->seek(42).ok());
    std::array<float, 2> values{};
    ASSERT_TRUE(reader->read_floats(values).ok());
    EXPECT_FLOAT_EQ(values[0], 1.0F);
    EXPECT_FLOAT_EQ(values[1], -2.0F);
    EXPECT_EQ(reader->position(), 50U);

    std::error_code error;
    std::filesystem::remove_all(fixture.dir, error);
}

TEST(BinaryReaderTest, OutOfRangeReadsDoNotAdvancePosition) {
    const auto fixture = make_fixture_file();

    auto reader = BinaryReader::open(fixture.path);
    ASSERT_TRUE(reader.ok());
    ASSERT_TRUE(reader->seek(47).ok());

    const auto u32 = reader->read_u32();
    ASSERT_FALSE(u32.ok());
    EXPECT_EQ(u32.status().code(), ErrorCode::kOutOfRange);
    EXPECT_EQ(reader->position(), 47U);

    const auto bytes = reader->read_bytes(4);
    ASSERT_FALSE(bytes.ok());
    EXPECT_EQ(bytes.status().code(), ErrorCode::kOutOfRange);
    EXPECT_EQ(reader->position(), 47U);

    std::array<float, 2> floats{};
    const auto status = reader->read_floats(floats);
    ASSERT_FALSE(status.ok());
    EXPECT_EQ(status.code(), ErrorCode::kOutOfRange);
    EXPECT_EQ(reader->position(), 47U);

    const auto u8 = reader->read_u8();
    ASSERT_TRUE(u8.ok());
    EXPECT_EQ(u8.value(), 0U);
    EXPECT_EQ(reader->position(), 48U);

    std::error_code error;
    std::filesystem::remove_all(fixture.dir, error);
}

TEST(BinaryReaderTest, SeekAndSkipBounds) {
    const auto fixture = make_fixture_file();

    auto reader = BinaryReader::open(fixture.path);
    ASSERT_TRUE(reader.ok());

    EXPECT_TRUE(reader->seek(50).ok());
    EXPECT_EQ(reader->remaining(), 0U);

    const auto past_end = reader->seek(51);
    ASSERT_FALSE(past_end.ok());
    EXPECT_EQ(past_end.code(), ErrorCode::kOutOfRange);
    EXPECT_EQ(reader->position(), 50U);

    const auto skip_past_end = reader->skip(1);
    ASSERT_FALSE(skip_past_end.ok());
    EXPECT_EQ(skip_past_end.code(), ErrorCode::kOutOfRange);
    EXPECT_EQ(reader->position(), 50U);

    ASSERT_TRUE(reader->seek(0).ok());
    ASSERT_TRUE(reader->skip(5).ok());
    EXPECT_EQ(reader->position(), 5U);

    const auto empty = reader->read_bytes(0);
    ASSERT_TRUE(empty.ok());
    EXPECT_TRUE(empty.value().empty());

    std::error_code error;
    std::filesystem::remove_all(fixture.dir, error);
}

TEST(BinaryReaderTest, OpenErrorPaths) {
    const auto empty = BinaryReader::open(std::filesystem::path{});
    ASSERT_FALSE(empty.ok());
    EXPECT_EQ(empty.status().code(), ErrorCode::kInvalidArgument);

    const auto missing = BinaryReader::open("/definitely/not/here/rookie_base.bin");
    ASSERT_FALSE(missing.ok());
    EXPECT_EQ(missing.status().code(), ErrorCode::kNotFound);

    const auto fixture = make_fixture_file();
    const auto directory = BinaryReader::open(fixture.dir);
    ASSERT_FALSE(directory.ok());
    EXPECT_EQ(directory.status().code(), ErrorCode::kIoError);

    std::error_code error;
    std::filesystem::remove_all(fixture.dir, error);
}

}  // namespace
}  // namespace rookie::base
