// Pattern: tests a Data Transfer Object.

#include "user.hpp"

#include <gtest/gtest.h>
#include <json/value.h>

TEST(UserTest, PassesTheHeadersOn) {
    const Json::Value user = icde::rest::makeUser({
        .id = "4b1f",
        .email = "jan@icde.nl",
        .name = "jan",
        .groups = "icde,admins",
    });

    EXPECT_EQ(user["id"].asString(), "4b1f");
    EXPECT_EQ(user["email"].asString(), "jan@icde.nl");
    EXPECT_EQ(user["name"].asString(), "jan");
    ASSERT_EQ(user["groups"].size(), 2U);
    EXPECT_EQ(user["groups"][0].asString(), "icde");
    EXPECT_EQ(user["groups"][1].asString(), "admins");
}

TEST(UserTest, GivesAnEmptyListWithoutGroups) {
    const Json::Value user = icde::rest::makeUser({.id = "4b1f"});

    EXPECT_TRUE(user["groups"].isArray());
    EXPECT_EQ(user["groups"].size(), 0U);
}
