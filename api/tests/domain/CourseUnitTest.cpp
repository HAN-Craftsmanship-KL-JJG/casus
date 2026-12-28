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

TEST(CourseUnitTest, AddsALearningOutcomeToAnOutcomeUnit) {
    const auto courseUnit = makeEmptyCourseUnit("A");

    const auto added = courseUnit->addLearningOutcome("Basics", 1, "Program");

    EXPECT_EQ(added->number(), 1);
    EXPECT_EQ(added->description(), "Program");
    ASSERT_EQ(courseUnit->outcomeUnits().at(0)->learningOutcomes().size(), 1);
    EXPECT_THROW(
        (void)courseUnit->addLearningOutcome("Unknown", 2, "Test"),
        NotFoundException
    );
}

TEST(CourseUnitTest, RefusesALearningOutcomeThatBreaksBR9) {
    const auto courseUnit = makeExampleCourseUnit("A");
    (void)courseUnit->addOutcomeUnit("Extra", 4);

    // Number 1 is in use in the other outcome unit.
    EXPECT_THROW(
        (void)courseUnit->addLearningOutcome("Extra", 1, "Build"),
        InvalidInputException
    );
    EXPECT_THROW(
        (void)courseUnit->addLearningOutcome("Extra", 0, "Build"),
        InvalidInputException
    );
    EXPECT_THROW(
        (void)courseUnit->addLearningOutcome("Extra", 2, " "),
        InvalidInputException
    );
    EXPECT_EQ(courseUnit->getLearningOutcomes().size(), 1);
}

TEST(CourseUnitTest, KeepsTheNumbersOfReusedLearningOutcomesUnique) {
    const auto courseUnit = makeEmptyCourseUnit("B");
    makeExampleCourseUnit("A")->findPart("A-LO")->reuseIn(*courseUnit);

    EXPECT_THROW(
        (void)courseUnit->addLearningOutcome("Basics", 1, "Program"),
        InvalidInputException
    );
    // Only the course unit of origin may change it (BR7).
    EXPECT_EQ(courseUnit->findOwnLearningOutcome("A-LO"), nullptr);
}

TEST(CourseUnitTest, RefusesToReuseALearningOutcomeWithAUsedNumber) {
    const auto courseUnit = makeExampleCourseUnit("B");

    EXPECT_THROW(
        makeExampleCourseUnit("A")->findPart("A-LO")->reuseIn(*courseUnit),
        InvalidInputException
    );
    EXPECT_EQ(courseUnit->getLearningOutcomes().size(), 1);
}

// The example lesson is in week 2, and the assessment ends in week 5.
TEST(CourseUnitTest, RefusesToReuseAPartOutsideTheDuration) {
    const auto origin = makeExampleCourseUnit("A");
    const auto courseUnit = makeEmptyCourseUnit("B", 1);
    origin->findPart("A-DIM")->reuseIn(*courseUnit);

    EXPECT_THROW(
        origin->findPart("A-LESSON")->reuseIn(*courseUnit),
        InvalidInputException
    );
    EXPECT_THROW(
        origin->findPart("A-ASSESSMENT")->reuseIn(*courseUnit),
        InvalidInputException
    );
    EXPECT_EQ(courseUnit->listReusedParts().size(), 1);
}

TEST(CourseUnitTest, ChangesTheNumberOfALearningOutcomeToAFreeOne) {
    const auto courseUnit = makeExampleCourseUnit("A");
    (void)courseUnit->addLearningOutcome("Software Design", 2, "Build");
    const auto first = courseUnit->findOwnLearningOutcome("A-LO");
    ASSERT_NE(first, nullptr);

    EXPECT_THROW(
        courseUnit->changeLearningOutcomeNumber(*first, 2),
        InvalidInputException
    );
    EXPECT_EQ(first->number(), 1);
    EXPECT_NO_THROW(courseUnit->changeLearningOutcomeNumber(*first, 1));
    courseUnit->changeLearningOutcomeNumber(*first, 3);
    EXPECT_EQ(first->number(), 3);
}

TEST(CourseUnitTest, RemovesEveryKindOfPart) {
    const auto courseUnit = makeExampleCourseUnit("A");

    // The dimension goes before the learning outcome, because its criterion
    // tests that learning outcome.
    for (const auto* const partId :
         {"A-LESSON", "A-ASSESSMENT", "A-DIM", "A-LO"}) {
        courseUnit->remove(*courseUnit->findPart(partId));
        EXPECT_EQ(courseUnit->findPart(partId), nullptr) << partId;
    }
}

TEST(CourseUnitTest, RefusesToRemoveAPartOfAnotherCourseUnit) {
    const auto lesson = makeExampleCourseUnit("B")->findPart("B-LESSON");

    EXPECT_THROW(
        makeExampleCourseUnit("A")->remove(*lesson),
        NotFoundException
    );
}

TEST(CourseUnitTest, KeepsTheOnlyLearningOutcomeOfACriterion) {
    const auto courseUnit = makeExampleCourseUnit("A");

    EXPECT_THROW(
        courseUnit->remove(*courseUnit->findPart("A-LO")),
        InvalidInputException
    );
    EXPECT_EQ(courseUnit->getLearningOutcomes().size(), 1);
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

TEST(PlanningTest, ChangesTheWeekOfALessonWithinTheDuration) {
    const auto courseUnit = icde::tests::makeExampleCourseUnit("A");
    const auto& planning = courseUnit->planning();
    const auto lesson = planning.findOwnLesson("A-LESSON");
    ASSERT_NE(lesson, nullptr);

    planning.changeLessonWeek(*lesson, 4);

    EXPECT_EQ(lesson->week(), 4);
    EXPECT_THROW(planning.changeLessonWeek(*lesson, 9), InvalidInputException);
    EXPECT_THROW(lesson->changeName(""), InvalidInputException);
    EXPECT_EQ(planning.findOwnLesson("A-DIM"), nullptr);
}

TEST(PlanningTest, ChangesTheWeeksOfAnAssessmentWithinTheDuration) {
    const auto courseUnit = icde::tests::makeExampleCourseUnit("A");
    const auto& planning = courseUnit->planning();
    const auto assessment = planning.findOwnAssessment("A-ASSESSMENT");
    ASSERT_NE(assessment, nullptr);

    planning.changeAssessmentWeeks(*assessment, 2, 4);

    EXPECT_EQ(assessment->startWeek(), 2);
    EXPECT_EQ(assessment->deadlineWeek(), 4);
    EXPECT_THROW(
        planning.changeAssessmentWeeks(*assessment, 4, 2),
        InvalidInputException
    );
    EXPECT_THROW(
        planning.changeAssessmentWeeks(*assessment, 2, 9),
        InvalidInputException
    );
    EXPECT_THROW(assessment->changeName(""), InvalidInputException);
    EXPECT_EQ(planning.findOwnAssessment("A-LESSON"), nullptr);
}
