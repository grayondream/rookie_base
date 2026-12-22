#include "uuid/uuid.h"

#include <gtest/gtest.h>

#include <string>
#include <unordered_set>

namespace rookie::base {
namespace {

TEST(UuidTest, NilUuidIsZero) {
    const Uuid id;
    EXPECT_TRUE(id.is_nil());
    EXPECT_EQ(id.version(), 0U);
    EXPECT_EQ(id.to_string(), "00000000-0000-0000-0000-000000000000");
    EXPECT_EQ(id.bytes(), Uuid::Bytes{});
}

TEST(UuidTest, GeneratesVersion7Identifiers) {
    const Uuid first = generate_uuid_v7();
    const Uuid second = generate_uuid_v7();

    EXPECT_FALSE(first.is_nil());
    EXPECT_NE(first, second);
    EXPECT_EQ(first.version(), 7U);
    EXPECT_EQ(second.version(), 7U);
    EXPECT_EQ(first.bytes()[8] & 0xC0U, 0x80U);
    EXPECT_EQ(second.bytes()[8] & 0xC0U, 0x80U);
}

TEST(UuidTest, GeneratesSupportedVersions) {
    const Uuid v1 = generate_uuid_v1();
    const Uuid v4 = generate_uuid_v4();
    const Uuid v6 = generate_uuid_v6();

    EXPECT_EQ(v1.version(), 1U);
    EXPECT_EQ(v4.version(), 4U);
    EXPECT_EQ(v6.version(), 6U);
    EXPECT_EQ(v4.bytes()[8] & 0xC0U, 0x80U);

    const Uuid v3 = generate_uuid_v3(kUuidNamespaceDns, "www.widgets.com");
    const Uuid v5 = generate_uuid_v5(kUuidNamespaceDns, "www.widgets.com");
    EXPECT_EQ(v3.version(), 3U);
    EXPECT_EQ(v5.version(), 5U);
    EXPECT_NE(v3, v5);
    EXPECT_EQ(generate_uuid_v5(kUuidNamespaceDns, "www.widgets.com"), v5);
    EXPECT_NE(generate_uuid_v5(kUuidNamespaceUrl, "www.widgets.com"), v5);
}

TEST(UuidTest, RoundTripsStringRepresentation) {
    const Uuid expected = generate_uuid_v5(kUuidNamespaceDns, "www.widgets.com");
    const std::string text = expected.to_string();

    ASSERT_EQ(text.size(), Uuid::kStringSize);
    const auto parsed = Uuid::from_string(text);
    ASSERT_TRUE(parsed.has_value());
    EXPECT_EQ(*parsed, expected);

    const auto parsed_upper = Uuid::from_string("E53D37DB-E4E0-484F-996F-3AB1D4701ABC");
    ASSERT_TRUE(parsed_upper.has_value());
    EXPECT_EQ(parsed_upper->to_string(), "e53d37db-e4e0-484f-996f-3ab1d4701abc");
    EXPECT_EQ(parsed_upper->to_string(true), "E53D37DB-E4E0-484F-996F-3AB1D4701ABC");
}

TEST(UuidTest, RejectsMalformedStrings) {
    EXPECT_FALSE(Uuid::from_string("").has_value());
    EXPECT_FALSE(Uuid::from_string("not-a-uuid").has_value());
    EXPECT_FALSE(Uuid::from_string("e53d37dbe4e0484f996f3ab1d4701abc").has_value());
    EXPECT_FALSE(Uuid::from_string("e53d37db-e4e0-484f-996f-3ab1d4701abz").has_value());
    EXPECT_FALSE(Uuid::from_string("e53d37db-e4e0-484f-996f-3ab1d4701abc-extra").has_value());
}

TEST(UuidTest, ExposesRawBytesAndOrdering) {
    const Uuid::Bytes bytes{0x00, 0x11, 0x22, 0x33, 0x44, 0x55, 0x76, 0x88,
                            0x99, 0xaa, 0xbb, 0xcc, 0xdd, 0xee, 0xff, 0x01};
    const Uuid id{bytes};
    EXPECT_EQ(id.bytes(), bytes);
    EXPECT_EQ(id.version(), 7U);
    EXPECT_EQ(id.to_string(), "00112233-4455-7688-99aa-bbccddeeff01");

    const Uuid lower{Uuid::Bytes{0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x70, 0x00,
                                 0x80, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01}};
    EXPECT_LT(lower, id);
}

TEST(UuidTest, HashSupportsUnorderedContainer) {
    std::unordered_set<Uuid> ids;
    for (int index = 0; index < 128; ++index) {
        ids.insert(generate_uuid_v5(kUuidNamespaceUrl, "item/" + std::to_string(index)));
    }
    EXPECT_EQ(ids.size(), 128U);
}

}  // namespace
}  // namespace rookie::base
