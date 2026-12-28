#include "PostgresOWERepository.hpp"

#include <drogon/orm/DbClient.h>
#include <gtest/gtest.h>

#include <cstdlib>
#include <exception>
#include <memory>
#include <string>
#include <vector>

#include "BeheerOWEHandler.hpp"
#include "DeelOnderdeelHandler.hpp"
#include "Documentsjabloon.hpp"
#include "HergebruikOnderdeelHandler.hpp"
#include "Les.hpp"
#include "OWE.hpp"
#include "OngeldigeInvoerException.hpp"
#include "Planning.hpp"
#include "PostgresDocumentsjabloonRepository.hpp"
#include "PostgresOpleidingRepository.hpp"
#include "SoortDocument.hpp"

namespace {

constexpr int studiepunten = 15;
constexpr int aantalWeken = 8;

// Integration tests: the handlers with the real repositories and a real PostgreSQL.
// They need a database with the migrations of db/, and the variables PGHOST, PGUSER and so on.
// Without PGHOST they are skipped, so a build without a database still works.
// Each test makes its own OWEs and deletes them, so the tests can run again on the same database.
class PostgresOWERepositoryTest : public testing::Test {
protected:
    void SetUp() override {
        if (std::getenv("PGHOST") == nullptr) { // NOLINT(concurrency-mt-unsafe): one thread
            GTEST_SKIP() << "PGHOST is not set, so there is no database to test with";
        }
        database_ = drogon::orm::DbClient::newPgClient("", 1);
        opleidingen_ = std::make_unique<icde::datalaag::PostgresOpleidingRepository>(database_);
        owes_ = std::make_unique<icde::datalaag::PostgresOWERepository>(database_);
        beheer_ = std::make_unique<icde::applicatie::BeheerOWEHandler>(*opleidingen_, *owes_);
        cleanUp();
        beheer_->maakOWE("HBO-ICT", "TEST-A", "First", studiepunten, aantalWeken, "Design",
                         studiepunten);
        beheer_->maakOWE("HBO-ICT", "TEST-B", "Second", studiepunten, aantalWeken, "Design",
                         studiepunten);
    }

    void TearDown() override {
        if (database_) {
            cleanUp();
        }
    }

    // B first, because it reuses onderdelen of A.
    void cleanUp() const {
        for (const auto* const code : {"TEST-B", "TEST-A"}) {
            if (const auto owe = owes_->zoek(code)) {
                owes_->verwijder(*owe);
            }
        }
    }

    // Stores a les in TEST-A and gives its id.
    [[nodiscard]] std::string makeLes() const {
        const auto owe = owes_->zoek("TEST-A");
        static_cast<void>(owe->planning().toevoegenLes("UML", 2, "Classes", {}));
        owes_->bewaar(*owe);
        return owes_->zoek("TEST-A")->planning().ownLessen().at(0)->id();
    }

    [[nodiscard]] const drogon::orm::DbClientPtr& database() const {
        return database_;
    }
    [[nodiscard]] icde::datalaag::PostgresOWERepository& owes() const {
        return *owes_;
    }
    [[nodiscard]] icde::applicatie::BeheerOWEHandler& beheer() const {
        return *beheer_;
    }

private:
    drogon::orm::DbClientPtr database_;
    std::unique_ptr<icde::datalaag::PostgresOpleidingRepository> opleidingen_;
    std::unique_ptr<icde::datalaag::PostgresOWERepository> owes_;
    std::unique_ptr<icde::applicatie::BeheerOWEHandler> beheer_;
};

} // namespace

TEST_F(PostgresOWERepositoryTest, StoresAndLoadsAnOWE) {
    beheer().toevoegenEVL("TEST-A", "Building", 4);

    const auto owe = owes().zoek("TEST-A");

    ASSERT_NE(owe, nullptr);
    EXPECT_FALSE(owe->id().empty());
    EXPECT_EQ(owe->naam(), "First");
    EXPECT_EQ(owe->opleidingNaam(), "HBO-ICT");
    EXPECT_EQ(owe->planning().aantalWeken(), 8);
    ASSERT_EQ(owe->evls().size(), 2);
    EXPECT_EQ(owe->evls().at(0)->naam(), "Building");
    EXPECT_EQ(owes().zoek("TEST-X"), nullptr);
}

TEST_F(PostgresOWERepositoryTest, KeepsTheFirstOfTwoChangesToOneField) {
    EXPECT_TRUE(beheer().changeOWE("TEST-A", "naam", "First", "By Jan"));
    EXPECT_FALSE(beheer().changeOWE("TEST-A", "naam", "First", "By Piet"));
    // Another field has no conflict.
    EXPECT_TRUE(beheer().changeOWE("TEST-A", "studiepunten", "15", "30"));

    const auto owe = owes().zoek("TEST-A");
    EXPECT_EQ(owe->naam(), "By Jan");
    EXPECT_EQ(owe->studiepunten(), 30);
}

// Two users load the OWE. Storing the new EVL of one must not undo the work of the other.
TEST_F(PostgresOWERepositoryTest, KeepsTheChangesOfOthersWhenItStoresSomethingNew) {
    const auto oldVersion = owes().zoek("TEST-A");
    EXPECT_TRUE(beheer().changeOWE("TEST-A", "naam", "First", "By Jan"));
    beheer().toevoegenEVL("TEST-A", "By Jan", 4);

    static_cast<void>(oldVersion->toevoegenEVL("By Piet", 4));
    owes().bewaar(*oldVersion);

    const auto owe = owes().zoek("TEST-A");
    EXPECT_EQ(owe->naam(), "By Jan");
    EXPECT_EQ(owe->evls().size(), 3);
}

TEST_F(PostgresOWERepositoryTest, SharesAndReusesALes) {
    const auto lesId = makeLes();
    icde::applicatie::DeelOnderdeelHandler share{owes()};
    icde::applicatie::HergebruikOnderdeelHandler reuse{owes()};
    EXPECT_EQ(owes().zoekGedeeldOnderdeel(lesId), nullptr);

    share.deel("TEST-A", lesId);
    reuse.opnemenOnderdeel("TEST-B", lesId);
    reuse.opnemenKopie("TEST-B", lesId);

    const auto owe = owes().zoek("TEST-B");
    ASSERT_EQ(owe->planning().hergebruikteLessen().size(), 1);
    EXPECT_EQ(owe->planning().hergebruikteLessen().at(0)->id(), lesId);
    ASSERT_EQ(owe->planning().ownLessen().size(), 1);
    EXPECT_NE(owe->planning().ownLessen().at(0)->id(), lesId);
    EXPECT_TRUE(owes().wordtHergebruikt(lesId));
    EXPECT_THROW(beheer().verwijderOWE("TEST-A"), icde::domein::OngeldigeInvoerException);
}

// The rule in the database works too, when the check of the handler comes too early (BR13).
TEST_F(PostgresOWERepositoryTest, TheDatabaseRefusesToDeleteAReusedOnderdeel) {
    const auto lesId = makeLes();
    icde::applicatie::DeelOnderdeelHandler{owes()}.deel("TEST-A", lesId);
    icde::applicatie::HergebruikOnderdeelHandler{owes()}.opnemenOnderdeel("TEST-B", lesId);

    EXPECT_THROW(owes().verwijder(*owes().zoek("TEST-A")), std::exception);
    // The transaction failed as a whole, so the les is still there.
    EXPECT_EQ(owes().zoek("TEST-A")->planning().ownLessen().size(), 1);
}

TEST_F(PostgresOWERepositoryTest, FindsNothingForAnIdThatIsNoUuid) {
    EXPECT_EQ(owes().zoekGedeeldOnderdeel("no uuid"), nullptr);
}

TEST_F(PostgresOWERepositoryTest, StoresAndLoadsADocumentsjabloon) {
    icde::datalaag::PostgresDocumentsjabloonRepository sjablonen{database()};
    database()->execSqlSync("DELETE FROM documentsjabloon WHERE naam = 'TEST'");

    sjablonen.bewaar(icde::domein::Documentsjabloon{{
        .naam = "TEST",
        .soortDocument = icde::domein::SoortDocument::TOETSPLANNING,
        .onderdelen = {"lessons", "rubric"},
        .opmaak = "#set text(size: 11pt)",
    }});
    const auto sjabloon = sjablonen.zoek("TEST");
    database()->execSqlSync("DELETE FROM documentsjabloon WHERE naam = 'TEST'");

    ASSERT_NE(sjabloon, nullptr);
    EXPECT_EQ(sjabloon->soortDocument(), icde::domein::SoortDocument::TOETSPLANNING);
    EXPECT_EQ(sjabloon->onderdelen(), (std::vector<std::string>{"lessons", "rubric"}));
    EXPECT_EQ(sjabloon->opmaak(), "#set text(size: 11pt)");
}
