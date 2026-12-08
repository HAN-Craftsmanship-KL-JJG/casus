#include "OpvragenDekkingController.hpp"

#include <gtest/gtest.h>
#include <json/value.h>

#include <vector>

#include "FakeOpleidingRepository.hpp"
#include "Opleiding.hpp"
#include "OpvragenDekkingHandler.hpp"

using icde::applicatie::OpvragenDekkingHandler;
using icde::domein::Opleiding;
using icde::rest::OpvragenDekkingController;
using icde::tests::FakeOpleidingRepository;

TEST(OpvragenDekkingControllerTest, GivesEachOpleidingAsAnObjectWithItsNaam) {
    FakeOpleidingRepository opleidingen{{Opleiding{"HBO-ICT"}}};
    const OpvragenDekkingHandler handler{opleidingen};
    const OpvragenDekkingController controller{handler};

    const Json::Value json = controller.geefOpleidingen();

    ASSERT_TRUE(json.isArray());
    ASSERT_EQ(json.size(), 1);
    EXPECT_EQ(json[0]["naam"].asString(), "HBO-ICT");
}

TEST(OpvragenDekkingControllerTest, GivesAnEmptyArrayWhenThereAreNoOpleidingen) {
    FakeOpleidingRepository opleidingen{std::vector<Opleiding>{}};
    const OpvragenDekkingHandler handler{opleidingen};
    const OpvragenDekkingController controller{handler};

    const Json::Value json = controller.geefOpleidingen();

    EXPECT_TRUE(json.isArray());
    EXPECT_TRUE(json.empty());
}
