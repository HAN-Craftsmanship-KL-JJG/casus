#include "gebruiker.hpp"

#include <gtest/gtest.h>
#include <json/value.h>

TEST(GebruikerTest, PassesTheHeadersOn) {
    const Json::Value gebruiker = icde::rest::makeGebruiker(
        {.id = "4b1f", .email = "jan@icde.nl", .naam = "jan", .groepen = "icde,beheer"});

    EXPECT_EQ(gebruiker["id"].asString(), "4b1f");
    EXPECT_EQ(gebruiker["email"].asString(), "jan@icde.nl");
    EXPECT_EQ(gebruiker["naam"].asString(), "jan");
    ASSERT_EQ(gebruiker["groepen"].size(), 2U);
    EXPECT_EQ(gebruiker["groepen"][0].asString(), "icde");
    EXPECT_EQ(gebruiker["groepen"][1].asString(), "beheer");
}

TEST(GebruikerTest, GivesAnEmptyListWithoutGroups) {
    const Json::Value gebruiker = icde::rest::makeGebruiker({.id = "4b1f"});

    EXPECT_TRUE(gebruiker["groepen"].isArray());
    EXPECT_EQ(gebruiker["groepen"].size(), 0U);
}
