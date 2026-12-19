#include "fs/binary_reader.h"

#include <array>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <filesystem>
#include <string>
#include <system_error>
#include <type_traits>
#include <utility>
#include <vector>

namespace rookie::base {

BinaryReader::BinaryReader(std::ifstream stream, std::size_t size, std::string path)
    : stream_(std::move(stream)), size_(size), path_(std::move(path)) {}

Result<BinaryReader> BinaryReader::open(const std::filesystem::path& path) {
    if (path.empty()) {
        return Status::error(ErrorCode::kInvalidArgument, "BinaryReader: path is empty");
    }
    std::error_code error;
    if (!std::filesystem::exists(path, error)) {
        return Status::errorf(ErrorCode::kNotFound, "BinaryReader: file does not exist: '{}'",
                              path.string());
    }
    if (!std::filesystem::is_regular_file(path, error)) {
        return Status::errorf(ErrorCode::kIoError, "BinaryReader: not a regular file: '{}'",
                              path.string());
    }
    const auto size = std::filesystem::file_size(path, error);
    if (error) {
        return Status::errorf(ErrorCode::kIoError,
                              "BinaryReader: failed to query size of '{}': {}", path.string(),
                              error.message());
    }
    std::ifstream stream(path, std::ios::binary);
    if (!stream) {
        return Status::errorf(ErrorCode::kIoError, "BinaryReader: failed to open '{}'",
                              path.string());
    }
    return BinaryReader(std::move(stream), static_cast<std::size_t>(size), path.string());
}

Status BinaryReader::seek(std::size_t offset) {
    if (offset > size_) {
        return Status::errorf(ErrorCode::kOutOfRange,
                              "BinaryReader: seek offset {} exceeds size {} in '{}'", offset,
                              size_, path_);
    }
    stream_.clear();
    stream_.seekg(static_cast<std::streamoff>(offset), std::ios::beg);
    if (!stream_) {
        return Status::errorf(ErrorCode::kIoError,
                              "BinaryReader: failed to seek to {} in '{}'", offset, path_);
    }
    position_ = offset;
    return Status::success();
}

Status BinaryReader::skip(std::size_t bytes) {
    if (bytes > remaining()) {
        return Status::errorf(ErrorCode::kOutOfRange,
                              "BinaryReader: skip of {} bytes at offset {} exceeds size {} in '{}'",
                              bytes, position_, size_, path_);
    }
    return seek(position_ + bytes);
}

Status BinaryReader::read_raw(char* data, std::size_t size) {
    if (size > remaining()) {
        return Status::errorf(
            ErrorCode::kOutOfRange,
            "BinaryReader: read of {} bytes at offset {} exceeds size {} in '{}'", size,
            position_, size_, path_);
    }
    if (size == 0) {
        return Status::success();
    }
    stream_.read(data, static_cast<std::streamsize>(size));
    if (stream_.gcount() != static_cast<std::streamsize>(size)) {
        return Status::errorf(ErrorCode::kIoError,
                              "BinaryReader: failed reading {} bytes at offset {} in '{}'", size,
                              position_, path_);
    }
    position_ += size;
    return Status::success();
}

Status BinaryReader::read_exact(std::span<std::byte> buffer) {
    if (buffer.empty()) {
        return Status::success();
    }
    std::vector<char> temp(buffer.size());
    auto status = read_raw(temp.data(), temp.size());
    if (!status.ok()) {
        return status;
    }
    std::memcpy(buffer.data(), temp.data(), temp.size());
    return Status::success();
}

Result<std::vector<std::byte>> BinaryReader::read_bytes(std::size_t count) {
    if (count > remaining()) {
        return Status::errorf(
            ErrorCode::kOutOfRange,
            "BinaryReader: read of {} bytes at offset {} exceeds size {} in '{}'", count,
            position_, size_, path_);
    }
    std::vector<char> temp(count);
    if (count > 0) {
        auto status = read_raw(temp.data(), temp.size());
        if (!status.ok()) {
            return status;
        }
    }
    std::vector<std::byte> bytes;
    bytes.reserve(count);
    for (const char character : temp) {
        bytes.push_back(static_cast<std::byte>(static_cast<unsigned char>(character)));
    }
    return bytes;
}

Result<std::string> BinaryReader::read_string(std::size_t count) {
    if (count > remaining()) {
        return Status::errorf(
            ErrorCode::kOutOfRange,
            "BinaryReader: read of {} bytes at offset {} exceeds size {} in '{}'", count,
            position_, size_, path_);
    }
    std::string result(count, '\0');
    if (count > 0) {
        auto status = read_raw(result.data(), count);
        if (!status.ok()) {
            return status;
        }
    }
    return result;
}

template <typename UInt>
Result<UInt> BinaryReader::read_unsigned_le() {
    static_assert(std::is_unsigned_v<UInt>);
    constexpr std::size_t kByteCount = sizeof(UInt);
    std::array<char, kByteCount> buffer{};
    auto status = read_raw(buffer.data(), kByteCount);
    if (!status.ok()) {
        return status;
    }
    UInt value = 0;
    for (std::size_t index = 0; index < kByteCount; ++index) {
        const auto byte = static_cast<UInt>(static_cast<unsigned char>(buffer[index]));
        value = static_cast<UInt>(value | static_cast<UInt>(byte << (8U * index)));
    }
    return value;
}

Result<std::uint8_t> BinaryReader::read_u8() {
    return read_unsigned_le<std::uint8_t>();
}

Result<std::uint16_t> BinaryReader::read_u16() {
    return read_unsigned_le<std::uint16_t>();
}

Result<std::uint32_t> BinaryReader::read_u32() {
    return read_unsigned_le<std::uint32_t>();
}

Result<std::uint64_t> BinaryReader::read_u64() {
    return read_unsigned_le<std::uint64_t>();
}

Result<std::int32_t> BinaryReader::read_i32() {
    auto bits = read_unsigned_le<std::uint32_t>();
    if (!bits.ok()) {
        return bits.status();
    }
    return std::bit_cast<std::int32_t>(bits.value());
}

Result<std::int64_t> BinaryReader::read_i64() {
    auto bits = read_unsigned_le<std::uint64_t>();
    if (!bits.ok()) {
        return bits.status();
    }
    return std::bit_cast<std::int64_t>(bits.value());
}

Result<float> BinaryReader::read_f32() {
    auto bits = read_unsigned_le<std::uint32_t>();
    if (!bits.ok()) {
        return bits.status();
    }
    return std::bit_cast<float>(bits.value());
}

Result<double> BinaryReader::read_f64() {
    auto bits = read_unsigned_le<std::uint64_t>();
    if (!bits.ok()) {
        return bits.status();
    }
    return std::bit_cast<double>(bits.value());
}

Status BinaryReader::read_floats(std::span<float> values) {
    if (values.empty()) {
        return Status::success();
    }
    constexpr std::size_t kElementBytes = sizeof(float);
    if (values.size() > remaining() / kElementBytes) {
        return Status::errorf(
            ErrorCode::kOutOfRange,
            "BinaryReader: read of {} floats at offset {} exceeds size {} in '{}'",
            values.size(), position_, size_, path_);
    }
    const std::size_t byte_count = values.size() * kElementBytes;
    std::vector<char> raw(byte_count);
    auto status = read_raw(raw.data(), raw.size());
    if (!status.ok()) {
        return status;
    }
    if constexpr (std::endian::native == std::endian::little) {
        std::memcpy(values.data(), raw.data(), byte_count);
    } else {
        for (std::size_t index = 0; index < values.size(); ++index) {
            const char* base = raw.data() + index * kElementBytes;
            const auto bits =
                static_cast<std::uint32_t>(static_cast<unsigned char>(base[0])) |
                (static_cast<std::uint32_t>(static_cast<unsigned char>(base[1])) << 8U) |
                (static_cast<std::uint32_t>(static_cast<unsigned char>(base[2])) << 16U) |
                (static_cast<std::uint32_t>(static_cast<unsigned char>(base[3])) << 24U);
            values[index] = std::bit_cast<float>(bits);
        }
    }
    return Status::success();
}

}  // namespace rookie::base
