#include "BeheerOWEHandler.hpp"

#include <gtest/gtest.h>

#include <string>
#include <vector>

#include "FakeOWERepository.hpp"
#include "FakeOpleidingRepository.hpp"
#include "NotFoundException.hpp"
#include "OngeldigeInvoerException.hpp"
#include "Opleiding.hpp"
#include "exampleOWE.hpp"

using icde::applicatie::BeheerOWEHandler;
using icde::domein::NotFoundException;
using icde::domein::OngeldigeInvoerException;
using icde::tests::makeEmptyOWE;
using icde::tests::makeExampleOWE;
using Texts = std::vector<std::string>;

namespace {

constexpr int studiepunten = 15;
constexpr int aantalWeken = 8;

class BeheerOWEHandlerTest : public testing::Test {
protected:
    icde::tests::FakeOpleidingRepository opleidingen{
        {icde::domein::Opleiding{"HBO-ICT"}, icde::domein::Opleiding{"Other"}}};
    icde::tests::FakeOWERepository owes{{makeExampleOWE("A"), makeEmptyOWE("B")}};
    BeheerOWEHandler handler{opleidingen, owes};
};

} // namespace

TEST_F(BeheerOWEHandlerTest, StoresANewOWE) {
    handler.maakOWE("HBO-ICT", "NEW", "Name", studiepunten, aantalWeken, "EVL", studiepunten);

    EXPECT_EQ(owes.stored(), Texts{"NEW"});
}

TEST_F(BeheerOWEHandlerTest, RefusesAUsedCodeAndAnUnknownOpleiding) {
    EXPECT_THROW(
        handler.maakOWE("HBO-ICT", "A", "Name", studiepunten, aantalWeken, "EVL", studiepunten),
        OngeldigeInvoerException);
    EXPECT_THROW(
        handler.maakOWE("Unknown", "NEW", "Name", studiepunten, aantalWeken, "EVL", studiepunten),
        NotFoundException);
    EXPECT_TRUE(owes.stored().empty());
}

TEST_F(BeheerOWEHandlerTest, ListsTheOWEsOfOneOpleiding) {
    EXPECT_EQ(handler.listOWEs("HBO-ICT").size(), 2);
    EXPECT_TRUE(handler.listOWEs("Other").empty());
    EXPECT_THROW((void)handler.listOWEs("Unknown"), NotFoundException);
}

TEST_F(BeheerOWEHandlerTest, ChangesOneField) {
    EXPECT_TRUE(handler.changeOWE("A", "aantalWeken", "8", "10"));

    EXPECT_EQ(owes.changes(), Texts{"A-ID OWE.aantalWeken 8 10"});
    // bewaar would store the whole OWE and undo the changes of others.
    EXPECT_TRUE(owes.stored().empty());
}

TEST_F(BeheerOWEHandlerTest, ReportsThatAnotherUserWasFirst) {
    owes.makeWijzigVeldFail();

    EXPECT_FALSE(handler.changeOWE("A", "naam", "Old", "New"));
}

TEST_F(BeheerOWEHandlerTest, RefusesAnInvalidNewValue) {
    EXPECT_THROW((void)handler.changeOWE("A", "naam", "Example", " "), OngeldigeInvoerException);
    EXPECT_THROW((void)handler.changeOWE("A", "studiepunten", "15", "15x"),
                 OngeldigeInvoerException);
    EXPECT_THROW((void)handler.changeOWE("A", "code", "A", "C"), OngeldigeInvoerException);
    EXPECT_TRUE(owes.changes().empty());
}

TEST_F(BeheerOWEHandlerTest, AddsAndDeletesAnEVL) {
    handler.toevoegenEVL("B", "Extra", 4);
    handler.verwijderEVL("B", "Basics");

    EXPECT_EQ(owes.stored(), Texts{"B"});
    EXPECT_EQ(owes.deleted(), Texts{"Basics"});
}

TEST_F(BeheerOWEHandlerTest, DeletesAnOWEOnlyWhenNobodyReusesItsOnderdelen) {
    const auto les = owes.zoekGedeeldOnderdeel("A-LES");
    les->hergebruikIn(*owes.zoek("B"));

    EXPECT_THROW(handler.verwijderOWE("A"), OngeldigeInvoerException);
    EXPECT_TRUE(owes.deleted().empty());

    handler.verwijderOWE("B");
    EXPECT_EQ(owes.deleted(), Texts{"B"});
}
