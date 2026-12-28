#include <gtest/gtest.h>

#include <memory>
#include <string>

#include "Beoordelingscriterium.hpp"
#include "CriteriumBeoordeeldRegel.hpp"
#include "CriteriumHeeftLesRegel.hpp"
#include "LeeruitkomstGetoetstRegel.hpp"
#include "LesDraagtBijRegel.hpp"
#include "OWE.hpp"
#include "Planning.hpp"
#include "SoortToetsmoment.hpp"
#include "ToetsdrukRegel.hpp"
#include "exampleOWE.hpp"

using icde::domein::SoortToetsmoment;
using icde::tests::makeEmptyOWE;
using icde::tests::makeExampleOWE;

TEST(ConsistentieregelTest, AcceptAConsistentOWE) {
    const auto owe = makeExampleOWE("A");

    EXPECT_TRUE(icde::domein::LeeruitkomstGetoetstRegel{}.controleer(*owe).empty());
    EXPECT_TRUE(icde::domein::LesDraagtBijRegel{}.controleer(*owe).empty());
    EXPECT_TRUE(icde::domein::CriteriumHeeftLesRegel{}.controleer(*owe).empty());
    EXPECT_TRUE(icde::domein::CriteriumBeoordeeldRegel{}.controleer(*owe).empty());
    EXPECT_TRUE(icde::domein::ToetsdrukRegel{}.controleer(*owe).empty());
}

TEST(LeeruitkomstGetoetstRegelTest, ReportsALeeruitkomstWithoutCriterium) {
    const auto owe = makeEmptyOWE("A");
    const auto leeruitkomst = makeExampleOWE("B")->zoekOnderdeel("B-LU");
    leeruitkomst->hergebruikIn(*owe);

    const auto overtredingen = icde::domein::LeeruitkomstGetoetstRegel{}.controleer(*owe);

    ASSERT_EQ(overtredingen.size(), 1);
    EXPECT_EQ(overtredingen.at(0).regel(), "BR1");
    EXPECT_TRUE(overtredingen.at(0).betreft(*leeruitkomst));
}

TEST(LesDraagtBijRegelTest, ReportsOnlyTheLesWithoutCriterium) {
    const auto owe = makeExampleOWE("A");
    const auto les = owe->planning().toevoegenLes("Guest lecture", 1, "", {});

    const auto overtredingen = icde::domein::LesDraagtBijRegel{}.controleer(*owe);

    ASSERT_EQ(overtredingen.size(), 1);
    EXPECT_EQ(overtredingen.at(0).regel(), "BR2");
    EXPECT_TRUE(overtredingen.at(0).betreft(*les));
    EXPECT_FALSE(overtredingen.at(0).betreft(*owe->zoekOnderdeel("A-LES")));
}

// A reused rubric without lessen and toetsmomenten breaks BR3 and BR4.
TEST(CriteriumRegelsTest, ReportACriteriumWithoutLesAndToetsmoment) {
    const auto owe = makeEmptyOWE("A");
    makeExampleOWE("B")->zoekOnderdeel("B-DIM")->hergebruikIn(*owe);

    const auto withoutLes = icde::domein::CriteriumHeeftLesRegel{}.controleer(*owe);
    const auto withoutToets = icde::domein::CriteriumBeoordeeldRegel{}.controleer(*owe);

    ASSERT_EQ(withoutLes.size(), 1);
    const std::shared_ptr<icde::domein::Beoordelingscriterium> criterium =
        withoutLes.at(0).criterium();
    EXPECT_EQ(withoutLes.at(0).regel(), "BR3");
    EXPECT_EQ(criterium->code(), "C1");
    ASSERT_EQ(withoutToets.size(), 1);
    EXPECT_EQ(withoutToets.at(0).regel(), "BR4");
}

TEST(ToetsdrukRegelTest, ReportsEachWeekWithMoreThanThreeToetsmomenten) {
    const auto owe = makeEmptyOWE("A");
    auto& planning = owe->planning();
    for (const int start : {1, 2, 3}) {
        (void)planning.toevoegenToetsmoment("Test", SoortToetsmoment::TOETS, start, 4, {});
    }
    // Three in week 3 and 4 is still allowed.
    EXPECT_TRUE(icde::domein::ToetsdrukRegel{}.controleer(*owe).empty());

    (void)planning.toevoegenToetsmoment("Fourth", SoortToetsmoment::OPDRACHT, 4, 4, {});
    const auto overtredingen = icde::domein::ToetsdrukRegel{}.controleer(*owe);

    ASSERT_EQ(overtredingen.size(), 1);
    EXPECT_EQ(overtredingen.at(0).regel(), "BR5");
    EXPECT_EQ(overtredingen.at(0).onderdelen().size(), 4);
    EXPECT_NE(overtredingen.at(0).melding().find("week 4"), std::string::npos);
}
