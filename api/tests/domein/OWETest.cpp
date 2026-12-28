#include "OWE.hpp"

#include <gtest/gtest.h>

#include "NotFoundException.hpp"
#include "OngeldigeInvoerException.hpp"
#include "Opleiding.hpp"
#include "Planning.hpp"
#include "SoortToetsmoment.hpp"
#include "exampleOWE.hpp"

using icde::domein::NotFoundException;
using icde::domein::OngeldigeInvoerException;
using icde::domein::Opleiding;
using icde::domein::SoortToetsmoment;
using icde::tests::makeEmptyOWE;
using icde::tests::makeExampleOWE;

TEST(OpleidingTest, MakesAnOWEWithItsFirstEVL) {
    Opleiding opleiding{"HBO-ICT"};

    const auto owe = opleiding.maakOWE("OOSE", "Software Engineering", 15, 16, "Design", 8);

    EXPECT_EQ(owe->code(), "OOSE");
    EXPECT_EQ(owe->opleidingNaam(), "HBO-ICT");
    EXPECT_EQ(owe->planning().aantalWeken(), 16);
    ASSERT_EQ(owe->evls().size(), 1);
    EXPECT_EQ(owe->evls().at(0)->naam(), "Design");
}

TEST(OpleidingTest, RefusesAnOWEThatBreaksBR8) {
    Opleiding opleiding{"HBO-ICT"};

    EXPECT_THROW((void)opleiding.maakOWE(" ", "Name", 15, 16, "EVL", 8), OngeldigeInvoerException);
    EXPECT_THROW((void)opleiding.maakOWE("C", "", 15, 16, "EVL", 8), OngeldigeInvoerException);
    EXPECT_THROW((void)opleiding.maakOWE("C", "Name", 0, 16, "EVL", 8), OngeldigeInvoerException);
    EXPECT_THROW((void)opleiding.maakOWE("C", "Name", 15, 0, "EVL", 8), OngeldigeInvoerException);
    EXPECT_THROW((void)opleiding.maakOWE("C", "Name", 15, 16, "", 8), OngeldigeInvoerException);
    EXPECT_THROW((void)opleiding.maakOWE("C", "Name", 15, 16, "EVL", 0), OngeldigeInvoerException);
}

TEST(OWETest, RefusesTwoEVLsWithOneNaam) {
    const auto owe = makeEmptyOWE("A");

    EXPECT_THROW((void)owe->toevoegenEVL("Basics", 5), OngeldigeInvoerException);
    EXPECT_EQ(owe->evls().size(), 1);
}

TEST(OWETest, DeletesAnEVLButNotTheLastOne) {
    const auto owe = makeEmptyOWE("A");
    (void)owe->toevoegenEVL("Extra", 4);

    owe->verwijderEVL("Basics");

    ASSERT_EQ(owe->evls().size(), 1);
    EXPECT_EQ(owe->evls().at(0)->naam(), "Extra");
    EXPECT_THROW(owe->verwijderEVL("Extra"), OngeldigeInvoerException);
    EXPECT_THROW(owe->verwijderEVL("Unknown"), NotFoundException);
}

TEST(OWETest, KeepsAnEVLThatHasLeeruitkomsten) {
    const auto owe = makeExampleOWE("A");
    (void)owe->toevoegenEVL("Extra", 4);

    EXPECT_THROW(owe->verwijderEVL("Software Design"), OngeldigeInvoerException);
    EXPECT_EQ(owe->evls().size(), 2);
}

TEST(OWETest, FindsEveryKindOfOnderdeelById) {
    const auto owe = makeExampleOWE("A");

    for (const auto* const onderdeelId : {"A-LU", "A-DIM", "A-LES", "A-TM"}) {
        const auto onderdeel = owe->zoekOnderdeel(onderdeelId);
        ASSERT_NE(onderdeel, nullptr) << onderdeelId;
        EXPECT_EQ(onderdeel->id(), onderdeelId);
    }
    EXPECT_EQ(owe->zoekOnderdeel("B-LES"), nullptr);
}

// The repository loads an onderdeel again for each OWE, so the same id is in another object.
TEST(OWETest, RecognisesAnOnderdeelThatWasLoadedTwice) {
    const auto owe = makeExampleOWE("A");
    const auto loadedAgain = makeExampleOWE("A");

    EXPECT_TRUE(owe->bevat(*loadedAgain->zoekOnderdeel("A-LES")));
    EXPECT_FALSE(owe->bevat(*makeExampleOWE("B")->zoekOnderdeel("B-LES")));
}

TEST(PlanningTest, RefusesAWeekOutsideTheLooptijd) {
    const auto owe = makeEmptyOWE("A");
    auto& planning = owe->planning();

    EXPECT_THROW((void)planning.toevoegenLes("Lesson", 0, "", {}), OngeldigeInvoerException);
    EXPECT_THROW((void)planning.toevoegenLes("Lesson", 5, "", {}), OngeldigeInvoerException);
    EXPECT_THROW((void)planning.toevoegenToetsmoment("Test", SoortToetsmoment::TOETS, 1, 5, {}),
                 OngeldigeInvoerException);
    EXPECT_THROW((void)planning.toevoegenToetsmoment("Test", SoortToetsmoment::TOETS, 3, 2, {}),
                 OngeldigeInvoerException);
    EXPECT_NO_THROW((void)planning.toevoegenLes("Lesson", 4, "", {}));
    EXPECT_EQ(planning.geefLessen().size(), 1);
    EXPECT_TRUE(planning.geefToetsmomenten().empty());
}

TEST(PlanningTest, KeepsTheLooptijdLongEnoughForThePlanning) {
    const auto owe = makeExampleOWE("A");

    EXPECT_THROW(owe->planning().changeAantalWeken(4), OngeldigeInvoerException);
    EXPECT_EQ(owe->planning().aantalWeken(), 8);
    // The toetsmoment ends in week 5.
    EXPECT_NO_THROW(owe->planning().changeAantalWeken(5));
    EXPECT_EQ(owe->planning().aantalWeken(), 5);
}
