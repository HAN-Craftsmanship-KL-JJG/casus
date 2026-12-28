// Pattern: tests the Repository, the Identity Map and the Optimistic Offline
// Lock.

#include "PostgresCourseUnitRepository.hpp"

#include <drogon/orm/DbClient.h>
#include <gtest/gtest.h>

#include <cstdlib>
#include <memory>
#include <string>
#include <vector>

#include "InvalidInputException.hpp"
#include "Lesson.hpp"
#include "ManageCourseUnitHandler.hpp"
#include "Planning.hpp"
#include "PostgresProgrammeRepository.hpp"
#include "ReusePartHandler.hpp"
#include "SharePartHandler.hpp"
#include "connectDatabase.hpp"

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
        database_ = icde::data::connectDatabase(1);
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

    // Stores a lesson in TEST-A and gives its id.
    [[nodiscard]] std::string makeLesson() const {
        const auto courseUnit = courseUnits_->find("TEST-A");
        static_cast<void>(
            courseUnit->planning().addLesson("UML", 2, "Classes", {})
        );
        courseUnits_->save(*courseUnit);
        return courseUnits_->find("TEST-A")
            ->planning()
            .ownLessons()
            .at(0)
            ->id();
    }

    // Stores a dimension with one criterion and one level in TEST-A.
    // With SQL, because no use case makes a dimension yet (UC03).
    void insertDimension() const {
        database_->execSqlSync(
            R"(WITH new_part AS (
                   INSERT INTO part DEFAULT VALUES RETURNING part_id
               ), new_dimension AS (
                   INSERT INTO dimension (part_id, name, course_unit_id)
                   SELECT part_id, 'Design', course_unit_id
                   FROM new_part, course_unit WHERE code = 'TEST-A'
                   RETURNING part_id
               ), new_criterion AS (
                   INSERT INTO criterion
                       (code, name, weight, minimum_score, dimension_id)
                   SELECT 'C1', 'Diagrams', 1, 5, part_id FROM new_dimension
                   RETURNING criterion_id
               )
               INSERT INTO level (score, description, criterion_id)
               SELECT 10, 'Good', criterion_id FROM new_criterion)"
        );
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

TEST_F(PostgresCourseUnitRepositoryTest, SharesAndReusesALesson) {
    const auto lessonId = makeLesson();
    icde::application::SharePartHandler share{courseUnits()};
    icde::application::ReusePartHandler reuse{courseUnits()};
    EXPECT_EQ(courseUnits().findSharedPart(lessonId), nullptr);

    share.share("TEST-A", lessonId);
    reuse.reusePart("TEST-B", lessonId);
    reuse.copyPart("TEST-B", lessonId);

    const auto courseUnit = courseUnits().find("TEST-B");
    ASSERT_EQ(courseUnit->planning().reusedLessons().size(), 1);
    EXPECT_EQ(courseUnit->planning().reusedLessons().at(0)->id(), lessonId);
    ASSERT_EQ(courseUnit->planning().ownLessons().size(), 1);
    EXPECT_NE(courseUnit->planning().ownLessons().at(0)->id(), lessonId);
    EXPECT_TRUE(courseUnits().isReused(lessonId));
    EXPECT_THROW(
        handler().removeCourseUnit("TEST-A"),
        icde::domain::InvalidInputException
    );
}

// The database keeps a course unit that still has criteria or levels, so
// remove() must delete those rows first.
TEST_F(PostgresCourseUnitRepositoryTest, RemovesACourseUnitWithARubric) {
    insertDimension();
    ASSERT_EQ(courseUnits().find("TEST-A")->listOwnParts().size(), 1);

    courseUnits().remove(*courseUnits().find("TEST-A"));

    EXPECT_EQ(courseUnits().find("TEST-A"), nullptr);
}

TEST_F(PostgresCourseUnitRepositoryTest, FindsNothingForAnIdThatIsNoUuid) {
    EXPECT_EQ(courseUnits().findSharedPart("no uuid"), nullptr);
}

TEST_F(PostgresCourseUnitRepositoryTest, StoresAndChangesALearningOutcome) {
    handler().addLearningOutcome("TEST-A", "Design", 1, "Draw a diagram");
    const auto learningOutcomeId =
        courseUnits().find("TEST-A")->getLearningOutcomes().at(0)->id();

    EXPECT_TRUE(
        handler().changeLearningOutcome(
            "TEST-A",
            learningOutcomeId,
            "number",
            "1",
            "2"
        )
    );
    EXPECT_TRUE(
        handler().changeLearningOutcome(
            "TEST-A",
            learningOutcomeId,
            "description",
            "Draw a diagram",
            "By Jan"
        )
    );
    // Piet started from the old text, so Jan was first (K8).
    EXPECT_FALSE(
        handler().changeLearningOutcome(
            "TEST-A",
            learningOutcomeId,
            "description",
            "Draw a diagram",
            "By Piet"
        )
    );

    const auto learningOutcomes =
        courseUnits().find("TEST-A")->getLearningOutcomes();
    ASSERT_EQ(learningOutcomes.size(), 1);
    EXPECT_EQ(learningOutcomes.at(0)->number(), 2);
    EXPECT_EQ(learningOutcomes.at(0)->description(), "By Jan");
}

TEST_F(PostgresCourseUnitRepositoryTest, RemovesAPartUnlessItIsReused) {
    handler().addLearningOutcome("TEST-A", "Design", 1, "Draw a diagram");
    const auto learningOutcomeId =
        courseUnits().find("TEST-A")->getLearningOutcomes().at(0)->id();
    const auto lessonId = makeLesson();
    icde::application::SharePartHandler{courseUnits()}.share(
        "TEST-A",
        lessonId
    );
    icde::application::ReusePartHandler{courseUnits()}.reusePart(
        "TEST-B",
        lessonId
    );

    handler().removePart("TEST-A", learningOutcomeId);

    EXPECT_TRUE(courseUnits().find("TEST-A")->getLearningOutcomes().empty());
    EXPECT_THROW(
        handler().removePart("TEST-A", lessonId),
        icde::domain::InvalidInputException
    );
    EXPECT_EQ(courseUnits().find("TEST-A")->planning().ownLessons().size(), 1);
}
