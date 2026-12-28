// Pattern: tests the Repository, the Identity Map and the Optimistic Offline
// Lock.

#include "PostgresCourseUnitRepository.hpp"

#include <drogon/orm/DbClient.h>
#include <gtest/gtest.h>

#include <algorithm>
#include <cstdlib>
#include <memory>
#include <string>
#include <vector>

#include "Assessment.hpp"
#include "AssessmentKind.hpp"
#include "AssessmentLoadRule.hpp"
#include "InvalidInputException.hpp"
#include "Lesson.hpp"
#include "LessonContributesRule.hpp"
#include "ManageCourseUnitHandler.hpp"
#include "ManagePlanningHandler.hpp"
#include "ManageRubricHandler.hpp"
#include "Planning.hpp"
#include "PostgresProgrammeRepository.hpp"
#include "ReusePartHandler.hpp"
#include "Rubric.hpp"
#include "SharePartHandler.hpp"
#include "connectDatabase.hpp"

namespace {

constexpr int credits = 15;
constexpr int numberOfWeeks = 8;
constexpr int weight = 40;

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
            "ICT",
            "TEST-A",
            "First",
            credits,
            numberOfWeeks,
            "Design",
            credits
        );
        handler_->createCourseUnit(
            "ICT",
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

    // Stores a learning outcome, and a dimension with the criterion C1
    // that tests it, in TEST-A.
    void addDimension() const {
        handler_->addLearningOutcome("TEST-A", "Design", 1, "Draw a diagram");
        icde::application::ManageRubricHandler{*courseUnits_}.addDimension(
            "TEST-A",
            "Diagrams",
            "C1",
            "Class diagram",
            weight,
            4,
            "",
            {{2, "Weak"}, {4, "Enough"}},
            {1}
        );
    }

    // Changes a field of the criterion of addDimension.
    [[nodiscard]] bool changeCriterion(
        const std::string& field,
        const std::string& oldValue,
        const std::string& newValue
    ) const {
        return icde::application::ManageRubricHandler{*courseUnits_}
            .changeCriterion(
                "TEST-A",
                "Diagrams",
                "C1",
                field,
                oldValue,
                newValue
            );
    }

    [[nodiscard]] icde::application::ManagePlanningHandler
    makePlanningHandler() const {
        return icde::application::ManagePlanningHandler{
            *courseUnits_,
            lessonRule_,
            assessmentLoadRule_
        };
    }

    [[nodiscard]] icde::data::PostgresCourseUnitRepository&
    courseUnits() const {
        return *courseUnits_;
    }
    [[nodiscard]] icde::data::PostgresProgrammeRepository& programmes() const {
        return *programmes_;
    }
    [[nodiscard]] icde::application::ManageCourseUnitHandler& handler() const {
        return *handler_;
    }

private:
    icde::domain::LessonContributesRule lessonRule_;
    icde::domain::AssessmentLoadRule assessmentLoadRule_;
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
    EXPECT_EQ(courseUnit->programmeName(), "ICT");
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

// TEST-B has a lesson of its own with a criterion of the reused dimension.
// That link goes with the reference, and TEST-A keeps everything (K11).
TEST_F(PostgresCourseUnitRepositoryTest, RemovesAReferenceAndItsLinks) {
    addDimension();
    auto planning = makePlanningHandler();
    static_cast<void>(planning.addLesson("TEST-A", "UML", 2, "", {"C1"}));
    const auto dimensionId =
        courseUnits().find("TEST-A")->rubric().ownDimensions().at(0)->id();
    icde::application::SharePartHandler{courseUnits()}.share(
        "TEST-A",
        dimensionId
    );
    icde::application::ReusePartHandler reuse{courseUnits()};
    reuse.reusePart("TEST-B", dimensionId);
    static_cast<void>(planning.addLesson("TEST-B", "Own", 2, "", {"C1"}));
    static_cast<void>(planning.addAssessment(
        "TEST-B",
        "Exam",
        icde::domain::AssessmentKind::TEST,
        2,
        4,
        {"C1"}
    ));

    reuse.removeReusedPart("TEST-B", dimensionId);

    const auto reusing = courseUnits().find("TEST-B");
    EXPECT_TRUE(reusing->listReusedParts().empty());
    EXPECT_FALSE(reusing->planning().ownLessons().at(0)->hasCriteria());
    EXPECT_TRUE(reusing->planning().ownAssessments().at(0)->criteria().empty());
    const auto origin = courseUnits().find("TEST-A");
    EXPECT_TRUE(origin->planning().ownLessons().at(0)->hasCriteria());
    EXPECT_FALSE(courseUnits().isReused(dimensionId));
}

// An own criterion tests a learning outcome of its own and a reused one.
TEST_F(PostgresCourseUnitRepositoryTest, RemovesAReusedLearningOutcome) {
    handler().addLearningOutcome("TEST-A", "Design", 1, "Draw a diagram");
    handler().addLearningOutcome("TEST-B", "Design", 2, "Build");
    const auto partId =
        courseUnits().find("TEST-A")->getLearningOutcomes().at(0)->id();
    icde::application::SharePartHandler{courseUnits()}.share("TEST-A", partId);
    icde::application::ReusePartHandler reuse{courseUnits()};
    reuse.reusePart("TEST-B", partId);
    icde::application::ManageRubricHandler{courseUnits()}.addDimension(
        "TEST-B",
        "Diagrams",
        "C1",
        "Class diagram",
        weight,
        4,
        "",
        {{4, "Enough"}},
        {1, 2}
    );

    reuse.removeReusedPart("TEST-B", partId);

    const auto criterion =
        courseUnits().find("TEST-B")->rubric().getCriteria().at(0);
    ASSERT_EQ(criterion->learningOutcomes().size(), 1);
    EXPECT_EQ(criterion->learningOutcomes().at(0)->number(), 2);
    EXPECT_FALSE(courseUnits().isReused(partId));
}

// The database keeps a course unit that still has criteria or levels, so
// remove() must delete those rows first.
TEST_F(PostgresCourseUnitRepositoryTest, RemovesACourseUnitWithARubric) {
    addDimension();
    ASSERT_EQ(courseUnits().find("TEST-A")->listOwnParts().size(), 2);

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

TEST_F(PostgresCourseUnitRepositoryTest, StoresARubric) {
    addDimension();

    const auto criterion = courseUnits()
                               .find("TEST-A")
                               ->rubric()
                               .findDimension("Diagrams")
                               ->findCriterion("C1");
    ASSERT_NE(criterion, nullptr);
    EXPECT_EQ(criterion->weight(), 40);
    EXPECT_EQ(criterion->minimumScore(), 4);
    ASSERT_EQ(criterion->levels().size(), 2);
    EXPECT_EQ(criterion->levels().at(1)->description(), "Enough");
    ASSERT_EQ(criterion->learningOutcomes().size(), 1);
    EXPECT_EQ(criterion->learningOutcomes().at(0)->number(), 1);
}

TEST_F(PostgresCourseUnitRepositoryTest, ChangesEachFieldOfACriterion) {
    addDimension();

    EXPECT_TRUE(changeCriterion("name", "Class diagram", "Classes"));
    EXPECT_TRUE(changeCriterion("weight", "40", "60"));
    EXPECT_TRUE(changeCriterion("minimumScore", "4", "8"));
    EXPECT_TRUE(changeCriterion("explanation", "", "Follows UML"));
    // Someone else changed 40 to 60 first (K8).
    EXPECT_FALSE(changeCriterion("weight", "40", "50"));

    const auto criterion =
        courseUnits().find("TEST-A")->rubric().getCriteria().at(0);
    EXPECT_EQ(criterion->name(), "Classes");
    EXPECT_EQ(criterion->weight(), 60);
    EXPECT_EQ(criterion->minimumScore(), 8);
    EXPECT_EQ(criterion->explanation(), "Follows UML");
}

TEST_F(PostgresCourseUnitRepositoryTest, AddsAndRemovesACriterion) {
    addDimension();
    icde::application::ManageRubricHandler rubrics{courseUnits()};
    rubrics.addCriterion(
        "TEST-A",
        "Diagrams",
        "C2",
        "Sequence diagram",
        weight,
        4,
        "",
        {{4, "Enough"}},
        {1}
    );

    rubrics.removeCriterion("TEST-A", "Diagrams", "C1");

    const auto criteria = courseUnits().find("TEST-A")->rubric().getCriteria();
    ASSERT_EQ(criteria.size(), 1);
    EXPECT_EQ(criteria.at(0)->code(), "C2");
}

TEST_F(PostgresCourseUnitRepositoryTest, StoresAndChangesALesson) {
    addDimension();
    auto planning = makePlanningHandler();
    EXPECT_TRUE(planning.addLesson("TEST-A", "UML", 2, "", {"C1"}).empty());
    const auto lessonId =
        courseUnits().find("TEST-A")->planning().ownLessons().at(0)->id();

    EXPECT_TRUE(
        planning.changeLesson("TEST-A", lessonId, "name", "UML", "Classes")
    );
    EXPECT_TRUE(planning.changeLesson("TEST-A", lessonId, "week", "2", "4"));
    EXPECT_TRUE(
        planning.changeLesson("TEST-A", lessonId, "description", "", "New")
    );
    // Someone else changed week 2 first (K8).
    EXPECT_FALSE(planning.changeLesson("TEST-A", lessonId, "week", "2", "3"));

    const auto lesson =
        courseUnits().find("TEST-A")->planning().ownLessons().at(0);
    EXPECT_EQ(lesson->name(), "Classes");
    EXPECT_EQ(lesson->week(), 4);
    EXPECT_EQ(lesson->description(), "New");
    EXPECT_EQ(lesson->criteria().at(0)->code(), "C1");
}

TEST_F(PostgresCourseUnitRepositoryTest, StoresAndChangesAnAssessment) {
    addDimension();
    auto planning = makePlanningHandler();
    static_cast<void>(planning.addAssessment(
        "TEST-A",
        "Exam",
        icde::domain::AssessmentKind::TEST,
        2,
        4,
        {"C1"}
    ));
    const auto partId =
        courseUnits().find("TEST-A")->planning().ownAssessments().at(0)->id();

    EXPECT_TRUE(
        planning.changeAssessment("TEST-A", partId, "name", "Exam", "Case")
    );
    EXPECT_TRUE(
        planning.changeAssessment("TEST-A", partId, "startWeek", "2", "3")
    );

    const auto assessment =
        courseUnits().find("TEST-A")->planning().ownAssessments().at(0);
    EXPECT_EQ(assessment->name(), "Case");
    EXPECT_EQ(assessment->startWeek(), 3);
    EXPECT_EQ(assessment->deadlineWeek(), 4);
    EXPECT_EQ(assessment->criteria().at(0)->code(), "C1");
}

// Twice, because another user can do the same first (K12).
TEST_F(PostgresCourseUnitRepositoryTest, LinksAndUnlinksACriterion) {
    addDimension();
    auto planning = makePlanningHandler();
    static_cast<void>(planning.addLesson("TEST-A", "UML", 2, "", {}));
    static_cast<void>(planning.addAssessment(
        "TEST-A",
        "Exam",
        icde::domain::AssessmentKind::TEST,
        2,
        4,
        {}
    ));
    const auto stored = courseUnits().find("TEST-A");
    const auto lesson = stored->planning().ownLessons().at(0);
    const auto assessment = stored->planning().ownAssessments().at(0);
    const auto criterion = stored->rubric().getCriteria().at(0);

    for (int time = 0; time < 2; ++time) {
        courseUnits().linkCriterion(*lesson, *criterion);
        courseUnits().linkCriterion(*assessment, *criterion);
    }
    const auto linked = courseUnits().find("TEST-A");
    EXPECT_EQ(linked->planning().ownLessons().at(0)->criteria().size(), 1);
    EXPECT_EQ(linked->planning().ownAssessments().at(0)->criteria().size(), 1);

    for (int time = 0; time < 2; ++time) {
        courseUnits().unlinkCriterion(*lesson, *criterion);
        courseUnits().unlinkCriterion(*assessment, *criterion);
    }
    const auto unlinked = courseUnits().find("TEST-A");
    EXPECT_FALSE(unlinked->planning().ownLessons().at(0)->hasCriteria());
    EXPECT_TRUE(
        unlinked->planning().ownAssessments().at(0)->criteria().empty()
    );
}

// Two users both start from week 2 to 4. The domain accepts a start in week 4
// and also a deadline in week 3, but the second one must fail (BR14).
TEST_F(PostgresCourseUnitRepositoryTest, KeepsTheWeeksOfAnAssessmentInOrder) {
    static_cast<void>(makePlanningHandler().addAssessment(
        "TEST-A",
        "Exam",
        icde::domain::AssessmentKind::TEST,
        2,
        4,
        {}
    ));
    const auto partId =
        courseUnits().find("TEST-A")->planning().ownAssessments().at(0)->id();

    EXPECT_TRUE(
        courseUnits().changeField(partId, "Assessment.startWeek", "2", "4")
    );
    EXPECT_FALSE(
        courseUnits().changeField(partId, "Assessment.deadlineWeek", "4", "3")
    );
}

// Two course units have the learning outcome, so this also tests that the
// programme comes with all its course units.
TEST_F(PostgresCourseUnitRepositoryTest, GivesTheCoverageOfAProgramme) {
    addDimension();
    const auto own =
        courseUnits().find("TEST-A")->getLearningOutcomes().front();
    const auto reusing = courseUnits().find("TEST-B");
    own->reuseIn(*reusing);
    courseUnits().save(*reusing);

    const auto programme = programmes().find("ICT");
    if (!programme) {
        FAIL() << "The programme ICT does not exist";
    }
    const auto all = programme->determineCoverage();

    const auto isOwn = [&own](const auto& coverage) {
        return coverage.learningOutcome().isSameAs(*own);
    };
    ASSERT_EQ(std::ranges::count_if(all, isOwn), 1);
    EXPECT_EQ(std::ranges::find_if(all, isOwn)->criteria().size(), 1);
    EXPECT_FALSE(programmes().find("Unknown").has_value());
}
