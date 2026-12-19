#pragma once

#include <cstddef>
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <span>
#include <string>
#include <vector>

#include "error/result.h"
#include "error/status.h"

namespace rookie::base {

// Sequential reader for little-endian binary files. Reads advance position on success and leave
// it unchanged on failure. Errors: kInvalidArgument (empty path), kNotFound, kIoError, and
// kOutOfRange (offset or read past end of file).
class BinaryReader {
public:
    BinaryReader(BinaryReader&&) noexcept = default;
    BinaryReader& operator=(BinaryReader&&) noexcept = default;
    BinaryReader(const BinaryReader&) = delete;
    BinaryReader& operator=(const BinaryReader&) = delete;

    [[nodiscard]] static Result<BinaryReader> open(const std::filesystem::path& path);

    [[nodiscard]] std::size_t position() const noexcept {
        return position_;
    }

    [[nodiscard]] std::size_t size() const noexcept {
        return size_;
    }

    [[nodiscard]] std::size_t remaining() const noexcept {
        return size_ - position_;
    }

    Status seek(std::size_t offset);
    Status skip(std::size_t bytes);

    Status read_exact(std::span<std::byte> buffer);
    [[nodiscard]] Result<std::vector<std::byte>> read_bytes(std::size_t count);
    [[nodiscard]] Result<std::string> read_string(std::size_t count);

    [[nodiscard]] Result<std::uint8_t> read_u8();
    [[nodiscard]] Result<std::uint16_t> read_u16();
    [[nodiscard]] Result<std::uint32_t> read_u32();
    [[nodiscard]] Result<std::uint64_t> read_u64();
    [[nodiscard]] Result<std::int32_t> read_i32();
    [[nodiscard]] Result<std::int64_t> read_i64();
    [[nodiscard]] Result<float> read_f32();
    [[nodiscard]] Result<double> read_f64();

    Status read_floats(std::span<float> values);

private:
    BinaryReader(std::ifstream stream, std::size_t size, std::string path);

    Status read_raw(char* data, std::size_t size);

    template <typename UInt>
    [[nodiscard]] Result<UInt> read_unsigned_le();

    std::ifstream stream_;
    std::size_t size_{0};
    std::size_t position_{0};
    std::string path_;
};

}  // namespace rookie::base
