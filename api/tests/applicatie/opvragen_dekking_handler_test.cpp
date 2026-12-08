#include "OpvragenDekkingHandler.hpp"

#include <gtest/gtest.h>

#include <vector>

#include "FakeOpleidingRepository.hpp"
#include "Opleiding.hpp"

using icde::applicatie::OpvragenDekkingHandler;
using icde::domein::Opleiding;
using icde::tests::FakeOpleidingRepository;

TEST(OpvragenDekkingHandlerTest, GivesAllOpleidingen) {
    FakeOpleidingRepository opleidingen{{Opleiding{"HBO-ICT"}, Opleiding{"Pabo"}}};
    const OpvragenDekkingHandler handler{opleidingen};

    const auto gevonden = handler.geefOpleidingen();

    ASSERT_EQ(gevonden.size(), 2);
    EXPECT_EQ(gevonden.at(0).naam(), "HBO-ICT");
    EXPECT_EQ(gevonden.at(1).naam(), "Pabo");
}

TEST(OpvragenDekkingHandlerTest, GivesNoOpleidingenWhenThereAreNone) {
    FakeOpleidingRepository opleidingen{std::vector<Opleiding>{}};
    const OpvragenDekkingHandler handler{opleidingen};

    EXPECT_TRUE(handler.geefOpleidingen().empty());
}
