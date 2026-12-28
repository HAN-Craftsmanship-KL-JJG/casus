#include "PostgresCourseUnitRepository.hpp"

#include <drogon/orm/DbClient.h>
#include <gtest/gtest.h>

#include <cstdlib>
#include <memory>

#include "ManageCourseUnitHandler.hpp"
#include "Planning.hpp"
#include "PostgresProgrammeRepository.hpp"

namespace {

constexpr int credits = 15;
constexpr int numberOfWeeks = 8;

// Integration tests: the handlers with the real repositories
// and a real PostgreSQL.
// They need a database with the migrations of db/, and the variables
// PGHOST, PGUSER and so on.
// Without PGHOST they are skipped, so a build without a database still works.
// Each test deletes the course units it makes, so the tests can run again
// on the same database.
class PostgresCourseUnitRepositoryTest : public testing::Test {
protected:
    void SetUp() override {
        // NOLINTNEXTLINE(concurrency-mt-unsafe): one thread
        if (std::getenv("PGHOST") == nullptr) {
            GTEST_SKIP()
                << "PGHOST is not set, so there is no database to test with";
        }
        database_ = drogon::orm::DbClient::newPgClient("", 1);
        programmes_ = std::make_unique<icde::data::PostgresProgrammeRepository>(
            database_
        );
        courseUnits_ =
            std::make_unique<icde::data::PostgresCourseUnitRepository>(
                database_
            );
        handler_ = std::make_unique<icde::application::ManageCourseUnitHandler>(
            *programmes_,
            *courseUnits_
        );
        cleanUp();
        handler_->createCourseUnit(
            "HBO-ICT",
            "TEST-A",
            "First",
            credits,
            numberOfWeeks,
            "Design",
            credits
        );
        handler_->createCourseUnit(
            "HBO-ICT",
            "TEST-B",
            "Second",
            credits,
            numberOfWeeks,
            "Design",
            credits
        );
    }

    void TearDown() override {
        if (database_) {
            cleanUp();
        }
    }

    // B first, because it reuses parts of A.
    void cleanUp() const {
        for (const auto* const code : {"TEST-B", "TEST-A"}) {
            if (const auto courseUnit = courseUnits_->find(code)) {
                courseUnits_->remove(*courseUnit);
            }
        }
    }

    [[nodiscard]] icde::data::PostgresCourseUnitRepository&
    courseUnits() const {
        return *courseUnits_;
    }
    [[nodiscard]] icde::application::ManageCourseUnitHandler& handler() const {
        return *handler_;
    }

private:
    drogon::orm::DbClientPtr database_;
    std::unique_ptr<icde::data::PostgresProgrammeRepository> programmes_;
    std::unique_ptr<icde::data::PostgresCourseUnitRepository> courseUnits_;
    std::unique_ptr<icde::application::ManageCourseUnitHandler> handler_;
};

} // namespace

TEST_F(PostgresCourseUnitRepositoryTest, StoresAndLoadsACourseUnit) {
    handler().addOutcomeUnit("TEST-A", "Building", 4);

    const auto courseUnit = courseUnits().find("TEST-A");

    ASSERT_NE(courseUnit, nullptr);
    EXPECT_FALSE(courseUnit->id().empty());
    EXPECT_EQ(courseUnit->name(), "First");
    EXPECT_EQ(courseUnit->programmeName(), "HBO-ICT");
    EXPECT_EQ(courseUnit->planning().numberOfWeeks(), 8);
    ASSERT_EQ(courseUnit->outcomeUnits().size(), 2);
    EXPECT_EQ(courseUnit->outcomeUnits().at(0)->name(), "Building");
    EXPECT_EQ(courseUnits().find("TEST-X"), nullptr);
}

TEST_F(PostgresCourseUnitRepositoryTest, KeepsTheFirstOfTwoChangesToOneField) {
    EXPECT_TRUE(
        handler().changeCourseUnit("TEST-A", "name", "First", "By Jan")
    );
    EXPECT_FALSE(
        handler().changeCourseUnit("TEST-A", "name", "First", "By Piet")
    );
    // Another field has no conflict.
    EXPECT_TRUE(handler().changeCourseUnit("TEST-A", "credits", "15", "30"));

    const auto courseUnit = courseUnits().find("TEST-A");
    EXPECT_EQ(courseUnit->name(), "By Jan");
    EXPECT_EQ(courseUnit->credits(), 30);
}

// Two users load the course unit, and both add something.
// The one who saves last must not undo the work of the first.
TEST_F(
    PostgresCourseUnitRepositoryTest,
    KeepsTheChangesOfOthersWhenItStoresSomethingNew
) {
    const auto oldVersion = courseUnits().find("TEST-A");
    EXPECT_TRUE(
        handler().changeCourseUnit("TEST-A", "name", "First", "By Jan")
    );
    handler().addOutcomeUnit("TEST-A", "By Jan", 4);

    static_cast<void>(oldVersion->addOutcomeUnit("By Piet", 4));
    courseUnits().save(*oldVersion);

    const auto courseUnit = courseUnits().find("TEST-A");
    EXPECT_EQ(courseUnit->name(), "By Jan");
    EXPECT_EQ(courseUnit->outcomeUnits().size(), 3);
}

TEST_F(PostgresCourseUnitRepositoryTest, FindsNothingForAnIdThatIsNoUuid) {
    EXPECT_EQ(courseUnits().findSharedPart("no uuid"), nullptr);
}
