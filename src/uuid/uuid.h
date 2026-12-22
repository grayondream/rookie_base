#pragma once

#include <array>
#include <compare>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <optional>
#include <string>
#include <string_view>

namespace rookie::base {

// Cross-platform RFC 9562 UUID value. The backend is encapsulated in the implementation so
// public headers do not expose third-party types.
class Uuid {
public:
    using Bytes = std::array<std::uint8_t, 16>;
    static constexpr std::size_t kByteSize = 16;
    static constexpr std::size_t kStringSize = 36;

    // Default construction yields the Nil UUID.
    constexpr Uuid() noexcept = default;
    explicit constexpr Uuid(Bytes bytes) noexcept : bytes_(bytes) {}

    [[nodiscard]] constexpr const Bytes& bytes() const noexcept {
        return bytes_;
    }

    [[nodiscard]] constexpr bool is_nil() const noexcept {
        return bytes_ == Bytes{};
    }

    // Version nibble from the UUID. Meaningful for standard RFC UUID values.
    [[nodiscard]] constexpr std::uint8_t version() const noexcept {
        return static_cast<std::uint8_t>(bytes_[6] >> 4);
    }

    // Lowercase canonical form (8-4-4-4-12) by default.
    [[nodiscard]] std::string to_string(bool uppercase = false) const;
    [[nodiscard]] static std::optional<Uuid> from_string(std::string_view text);

    friend constexpr bool operator==(const Uuid& lhs, const Uuid& rhs) noexcept = default;
    friend constexpr auto operator<=>(const Uuid& lhs, const Uuid& rhs) noexcept = default;

private:
    Bytes bytes_{};
};

// RFC 9562 well-known name namespaces for generate_uuid_v3()/generate_uuid_v5().
inline constexpr Uuid kUuidNamespaceDns{
    Uuid::Bytes{0x6b, 0xa7, 0xb8, 0x10, 0x9d, 0xad, 0x11, 0xd1,
                0x80, 0xb4, 0x00, 0xc0, 0x4f, 0xd4, 0x30, 0xc8}};
inline constexpr Uuid kUuidNamespaceUrl{
    Uuid::Bytes{0x6b, 0xa7, 0xb8, 0x11, 0x9d, 0xad, 0x11, 0xd1,
                0x80, 0xb4, 0x00, 0xc0, 0x4f, 0xd4, 0x30, 0xc8}};
inline constexpr Uuid kUuidNamespaceOid{
    Uuid::Bytes{0x6b, 0xa7, 0xb8, 0x12, 0x9d, 0xad, 0x11, 0xd1,
                0x80, 0xb4, 0x00, 0xc0, 0x4f, 0xd4, 0x30, 0xc8}};
inline constexpr Uuid kUuidNamespaceX500{
    Uuid::Bytes{0x6b, 0xa7, 0xb8, 0x14, 0x9d, 0xad, 0x11, 0xd1,
                0x80, 0xb4, 0x00, 0xc0, 0x4f, 0xd4, 0x30, 0xc8}};

[[nodiscard]] Uuid generate_uuid_v1();
[[nodiscard]] Uuid generate_uuid_v3(const Uuid& name_space, std::string_view name);
[[nodiscard]] Uuid generate_uuid_v4();
[[nodiscard]] Uuid generate_uuid_v5(const Uuid& name_space, std::string_view name);
[[nodiscard]] Uuid generate_uuid_v6();
[[nodiscard]] Uuid generate_uuid_v7();

}  // namespace rookie::base

template <>
struct std::hash<rookie::base::Uuid> {
    [[nodiscard]] std::size_t operator()(const rookie::base::Uuid& uuid) const noexcept;
};
