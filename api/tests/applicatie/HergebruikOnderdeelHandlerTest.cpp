#include "HergebruikOnderdeelHandler.hpp"

#include <gtest/gtest.h>

#include <memory>
#include <string>
#include <vector>

#include "Beoordelingscriterium.hpp"
#include "DeelOnderdeelHandler.hpp"
#include "FakeOWERepository.hpp"
#include "Les.hpp"
#include "NotFoundException.hpp"
#include "OWE.hpp"
#include "OWEOnderdeel.hpp"
#include "OngeldigeInvoerException.hpp"
#include "Planning.hpp"
#include "exampleOWE.hpp"

using icde::applicatie::DeelOnderdeelHandler;
using icde::applicatie::HergebruikOnderdeelHandler;
using icde::domein::NotFoundException;
using icde::domein::OngeldigeInvoerException;
using icde::tests::FakeOWERepository;
using icde::tests::makeEmptyOWE;
using icde::tests::makeExampleOWE;
using Texts = std::vector<std::string>;

TEST(HergebruikOnderdeelHandlerTest, ShowsOnlyOnderdelenThatTheOWEDoesNotHave) {
    FakeOWERepository owes{{makeExampleOWE("A"), makeEmptyOWE("B")}};
    HergebruikOnderdeelHandler handler{owes};

    EXPECT_TRUE(handler.geefGedeeldeOnderdelen("A").empty());
    EXPECT_EQ(handler.geefGedeeldeOnderdelen("B").size(), 4);
    handler.opnemenOnderdeel("B", "A-LES");
    EXPECT_EQ(handler.geefGedeeldeOnderdelen("B").size(), 3);
}

TEST(HergebruikOnderdeelHandlerTest, ReusesEveryKindAsTheSameObject) {
    FakeOWERepository owes{{makeExampleOWE("A"), makeEmptyOWE("B")}};
    HergebruikOnderdeelHandler handler{owes};

    for (const auto* const onderdeelId : {"A-LU", "A-DIM", "A-LES", "A-TM"}) {
        handler.opnemenOnderdeel("B", onderdeelId);
        // The same object, so a change of the original is visible here too (BR6).
        EXPECT_EQ(owes.zoek("B")->zoekOnderdeel(onderdeelId),
                  owes.zoek("A")->zoekOnderdeel(onderdeelId));
    }
    EXPECT_EQ(owes.zoek("B")->listReusedOnderdelen().size(), 4);
    EXPECT_TRUE(owes.zoek("B")->listOwnOnderdelen().empty());
    EXPECT_EQ(owes.stored().size(), 4);
}

TEST(HergebruikOnderdeelHandlerTest, RefusesAnUnknownOnderdeel) {
    FakeOWERepository owes{{makeExampleOWE("A"), makeEmptyOWE("B")}};
    HergebruikOnderdeelHandler handler{owes};

    EXPECT_THROW(handler.opnemenOnderdeel("B", "gone"), NotFoundException);
    // The OWE has this one already, so nothing has to change.
    EXPECT_NO_THROW(handler.opnemenOnderdeel("A", "A-LES"));
    EXPECT_THROW(handler.opnemenOnderdeel("X", "A-LES"), NotFoundException);
    EXPECT_TRUE(owes.stored().empty());
}

TEST(HergebruikOnderdeelHandlerTest, CopiesALesWithoutItsCriteria) {
    FakeOWERepository owes{{makeExampleOWE("A"), makeEmptyOWE("B")}};
    HergebruikOnderdeelHandler handler{owes};

    handler.opnemenKopie("B", "A-LES");

    const auto lessen = owes.zoek("B")->planning().ownLessen();
    ASSERT_EQ(lessen.size(), 1);
    EXPECT_EQ(lessen.at(0)->naam(), "UML");
    EXPECT_TRUE(lessen.at(0)->id().empty());
    EXPECT_FALSE(lessen.at(0)->heeftCriteria());
    EXPECT_FALSE(lessen.at(0)->isShared());
}

TEST(HergebruikOnderdeelHandlerTest, RefusesACopyThatDoesNotFit) {
    FakeOWERepository owes{{makeExampleOWE("A"), makeEmptyOWE("B")}};
    HergebruikOnderdeelHandler handler{owes};

    // The toetsmoment ends in week 5, and B has 4 weeks.
    EXPECT_THROW(handler.opnemenKopie("B", "A-TM"), OngeldigeInvoerException);
    // A leeruitkomst and a dimensie cannot be copied.
    EXPECT_THROW(handler.opnemenKopie("B", "A-LU"), OngeldigeInvoerException);
    EXPECT_THROW(handler.opnemenKopie("B", "A-DIM"), OngeldigeInvoerException);
    EXPECT_TRUE(owes.stored().empty());
}

TEST(DeelOnderdeelHandlerTest, SharesAnOnderdeelOnce) {
    const auto owe = makeEmptyOWE("B");
    icde::domein::PlanningData data;
    data.lessen.push_back(std::make_shared<icde::domein::Les>(
        icde::domein::OnderdeelData{.id = "B-LES", .gedeeld = false}, "Lesson", 1, "",
        std::vector<std::shared_ptr<icde::domein::Beoordelingscriterium>>{}));
    owe->planning() = icde::domein::Planning{4, data};
    FakeOWERepository owes{{owe}};
    DeelOnderdeelHandler handler{owes};

    handler.deel("B", "B-LES");
    handler.deel("B", "B-LES");

    EXPECT_TRUE(owe->zoekOnderdeel("B-LES")->isShared());
    EXPECT_EQ(owes.changes(), Texts{"B-LES OWEOnderdeel.gedeeld false true"});
    EXPECT_THROW(handler.deel("B", "gone"), NotFoundException);
}
