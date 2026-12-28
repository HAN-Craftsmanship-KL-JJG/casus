// Pattern: tests the Domain Model.

#include <gtest/gtest.h>

#include "AssessmentKind.hpp"
#include "InvalidInputException.hpp"
#include "NotFoundException.hpp"
#include "Planning.hpp"
#include "Programme.hpp"
#include "exampleCourseUnit.hpp"

using icde::domain::AssessmentKind;
using icde::domain::InvalidInputException;
using icde::domain::NotFoundException;
using icde::domain::Programme;
using icde::tests::makeEmptyCourseUnit;
using icde::tests::makeExampleCourseUnit;

TEST(ProgrammeTest, MakesACourseUnitWithItsFirstOutcomeUnit) {
    Programme programme{"HBO-ICT"};

    const auto courseUnit = programme.createCourseUnit(
        "OOSE",
        "Software Engineering",
        15,
        16,
        "Design",
        8
    );

    EXPECT_EQ(courseUnit->code(), "OOSE");
    EXPECT_EQ(courseUnit->programmeName(), "HBO-ICT");
    EXPECT_EQ(courseUnit->planning().numberOfWeeks(), 16);
    ASSERT_EQ(courseUnit->outcomeUnits().size(), 1);
    EXPECT_EQ(courseUnit->outcomeUnits().at(0)->name(), "Design");
}

TEST(ProgrammeTest, RefusesACourseUnitThatBreaksBR8) {
    Programme programme{"HBO-ICT"};

    EXPECT_THROW(
        (void)programme.createCourseUnit(" ", "Name", 15, 16, "Design", 8),
        InvalidInputException
    );
    EXPECT_THROW(
        (void)programme.createCourseUnit("C", "", 15, 16, "Design", 8),
        InvalidInputException
    );
    EXPECT_THROW(
        (void)programme.createCourseUnit("C", "Name", 0, 16, "Design", 8),
        InvalidInputException
    );
    EXPECT_THROW(
        (void)programme.createCourseUnit("C", "Name", 15, 0, "Design", 8),
        InvalidInputException
    );
    EXPECT_THROW(
        (void)programme.createCourseUnit("C", "Name", 15, 16, "", 8),
        InvalidInputException
    );
    EXPECT_THROW(
        (void)programme.createCourseUnit("C", "Name", 15, 16, "Design", 0),
        InvalidInputException
    );
}

TEST(CourseUnitTest, RefusesTwoOutcomeUnitsWithOneName) {
    const auto courseUnit = makeEmptyCourseUnit("A");

    EXPECT_THROW(
        (void)courseUnit->addOutcomeUnit("Basics", 5),
        InvalidInputException
    );
    EXPECT_EQ(courseUnit->outcomeUnits().size(), 1);
}

TEST(CourseUnitTest, DeletesAnOutcomeUnitButNotTheLastOne) {
    const auto courseUnit = makeEmptyCourseUnit("A");
    (void)courseUnit->addOutcomeUnit("Extra", 4);

    courseUnit->removeOutcomeUnit("Basics");

    ASSERT_EQ(courseUnit->outcomeUnits().size(), 1);
    EXPECT_EQ(courseUnit->outcomeUnits().at(0)->name(), "Extra");
    EXPECT_THROW(courseUnit->removeOutcomeUnit("Extra"), InvalidInputException);
    EXPECT_THROW(courseUnit->removeOutcomeUnit("Unknown"), NotFoundException);
}

TEST(CourseUnitTest, KeepsAnOutcomeUnitThatHasLearningOutcomes) {
    const auto courseUnit = makeExampleCourseUnit("A");
    (void)courseUnit->addOutcomeUnit("Extra", 4);

    EXPECT_THROW(
        courseUnit->removeOutcomeUnit("Software Design"),
        InvalidInputException
    );
    EXPECT_EQ(courseUnit->outcomeUnits().size(), 2);
}

TEST(CourseUnitTest, FindsEveryKindOfPartById) {
    const auto courseUnit = makeExampleCourseUnit("A");

    for (const auto* const partId :
         {"A-LO", "A-DIM", "A-LESSON", "A-ASSESSMENT"}) {
        const auto part = courseUnit->findPart(partId);
        ASSERT_NE(part, nullptr) << partId;
        EXPECT_EQ(part->id(), partId);
    }
    EXPECT_EQ(courseUnit->findPart("B-LESSON"), nullptr);
}

// The repository loads a part again for each course unit, so the same id
// is in another object.
TEST(CourseUnitTest, RecognisesAPartThatWasLoadedTwice) {
    const auto courseUnit = makeExampleCourseUnit("A");
    const auto loadedAgain = makeExampleCourseUnit("A");

    EXPECT_TRUE(courseUnit->contains(*loadedAgain->findPart("A-LESSON")));
    EXPECT_FALSE(
        courseUnit->contains(*makeExampleCourseUnit("B")->findPart("B-LESSON"))
    );
}

TEST(PlanningTest, RefusesAWeekOutsideTheDuration) {
    const auto courseUnit = makeEmptyCourseUnit("A");
    auto& planning = courseUnit->planning();

    EXPECT_THROW(
        (void)planning.addLesson("Lesson", 0, "", {}),
        InvalidInputException
    );
    EXPECT_THROW(
        (void)planning.addLesson("Lesson", 5, "", {}),
        InvalidInputException
    );
    EXPECT_THROW(
        (void)planning.addAssessment("Test", AssessmentKind::TEST, 1, 5, {}),
        InvalidInputException
    );
    EXPECT_THROW(
        (void)planning.addAssessment("Test", AssessmentKind::TEST, 3, 2, {}),
        InvalidInputException
    );
    EXPECT_NO_THROW((void)planning.addLesson("Lesson", 4, "", {}));
    EXPECT_EQ(planning.getLessons().size(), 1);
    EXPECT_TRUE(planning.getAssessments().empty());
}

TEST(PlanningTest, KeepsTheDurationLongEnoughForThePlanning) {
    const auto courseUnit = makeExampleCourseUnit("A");

    EXPECT_THROW(
        courseUnit->planning().changeNumberOfWeeks(4),
        InvalidInputException
    );
    EXPECT_EQ(courseUnit->planning().numberOfWeeks(), 8);
    // The assessment ends in week 5.
    EXPECT_NO_THROW(courseUnit->planning().changeNumberOfWeeks(5));
    EXPECT_EQ(courseUnit->planning().numberOfWeeks(), 5);
}
