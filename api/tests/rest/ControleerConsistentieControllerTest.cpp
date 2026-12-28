#include "ControleerConsistentieController.hpp"

#include <gtest/gtest.h>
#include <json/value.h>

#include <memory>

#include "ControleerConsistentieHandler.hpp"
#include "CriteriumHeeftLesRegel.hpp"
#include "FakeOWERepository.hpp"
#include "LeeruitkomstGetoetstRegel.hpp"
#include "OWE.hpp"
#include "OWEOnderdeel.hpp"
#include "exampleOWE.hpp"

TEST(ControleerConsistentieControllerTest, GivesEachOvertredingWithItsRegelAndMelding) {
    const std::shared_ptr<icde::domein::OWE> owe = icde::tests::makeEmptyOWE("A");
    const std::shared_ptr<icde::domein::OWEOnderdeel> leeruitkomst =
        icde::tests::makeExampleOWE("B")->zoekOnderdeel("B-LU");
    leeruitkomst->hergebruikIn(*owe);
    icde::tests::FakeOWERepository owes{{owe}};
    const icde::domein::LeeruitkomstGetoetstRegel regel;
    const icde::applicatie::ControleerConsistentieHandler handler{owes, {&regel}};
    const icde::rest::ControleerConsistentieController controller{handler};

    const auto json = controller.controleer("A");

    ASSERT_EQ(json.size(), 1);
    EXPECT_EQ(json[0]["rule"].asString(), "BR1");
    EXPECT_EQ(json[0]["message"].asString(), "Learning outcome 1 is not tested by any criterion.");
}

TEST(ControleerConsistentieControllerTest, GivesAnEmptyArrayForAConsistentOWE) {
    icde::tests::FakeOWERepository owes{{icde::tests::makeExampleOWE("A")}};
    const icde::domein::CriteriumHeeftLesRegel regel;
    const icde::applicatie::ControleerConsistentieHandler handler{owes, {&regel}};
    const icde::rest::ControleerConsistentieController controller{handler};

    const auto json = controller.controleer("A");

    EXPECT_TRUE(json.isArray());
    EXPECT_TRUE(json.empty());
}
