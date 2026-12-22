#include "uuid/uuid.h"

#include <modern-uuid/uuid.h>

#include <algorithm>
#include <array>
#include <span>

namespace rookie::base {
namespace {

muuid::uuid to_backend(const Uuid& uuid) noexcept {
    std::array<std::uint8_t, Uuid::kByteSize> bytes = uuid.bytes();
    return muuid::uuid(bytes);
}

Uuid from_backend(const muuid::uuid& uuid) noexcept {
    Uuid::Bytes bytes{};
    std::copy(uuid.bytes.begin(), uuid.bytes.end(), bytes.begin());
    return Uuid{bytes};
}

}  // namespace

std::string Uuid::to_string(bool uppercase) const {
    return to_backend(*this).to_string(uppercase ? muuid::uuid::uppercase : muuid::uuid::lowercase);
}

std::optional<Uuid> Uuid::from_string(std::string_view text) {
    if (text.size() != kStringSize) {
        return std::nullopt;
    }

    const std::span<const char> chars(text.data(), text.size());
    const auto parsed = muuid::uuid::from_chars(chars);
    if (!parsed) {
        return std::nullopt;
    }
    return from_backend(*parsed);
}

Uuid generate_uuid_v1() {
    return from_backend(muuid::uuid::generate_time_based());
}

Uuid generate_uuid_v3(const Uuid& name_space, std::string_view name) {
    return from_backend(muuid::uuid::generate_md5(to_backend(name_space), name));
}

Uuid generate_uuid_v4() {
    return from_backend(muuid::uuid::generate_random());
}

Uuid generate_uuid_v5(const Uuid& name_space, std::string_view name) {
    return from_backend(muuid::uuid::generate_sha1(to_backend(name_space), name));
}

Uuid generate_uuid_v6() {
    return from_backend(muuid::uuid::generate_reordered_time_based());
}

Uuid generate_uuid_v7() {
    return from_backend(muuid::uuid::generate_unix_time_based());
}

}  // namespace rookie::base

std::size_t std::hash<rookie::base::Uuid>::operator()(
    const rookie::base::Uuid& uuid) const noexcept {
    std::array<std::uint8_t, rookie::base::Uuid::kByteSize> bytes = uuid.bytes();
    return std::hash<muuid::uuid>{}(muuid::uuid(bytes));
}
