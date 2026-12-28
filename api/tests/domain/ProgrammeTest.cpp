// Pattern: tests the Domain Model.

#include "Programme.hpp"

#include <gtest/gtest.h>

#include "LearningOutcome.hpp"
#include "Planning.hpp"
#include "Rubric.hpp"
#include "exampleCourseUnit.hpp"

using icde::domain::Programme;
using icde::tests::makeEmptyCourseUnit;
using icde::tests::makeExampleCourseUnit;

TEST(ProgrammeTest, KeepsItsName) {
    const icde::domain::Programme programme{"HBO-ICT"};

    EXPECT_EQ(programme.name(), "HBO-ICT");
}

TEST(ProgrammeTest, CreatesACourseUnitWithAnEmptyRubricAndPlanning) {
    icde::domain::Programme programme{"HBO-ICT"};

    const auto courseUnit = programme.createCourseUnit(
        "OOSE-DT",
        "Object Oriented Software Engineering",
        15,
        16,
        "Design",
        15
    );

    EXPECT_TRUE(courseUnit->rubric().listDimensions().empty());
    EXPECT_TRUE(courseUnit->planning().getLessons().empty());
    EXPECT_EQ(courseUnit->planning().numberOfWeeks(), 16);
}

TEST(ProgrammeTest, GivesTheCoverageOfEachLearningOutcome) {
    const auto courseUnit = makeExampleCourseUnit("A");
    static_cast<void>(
        courseUnit->addLearningOutcome("Software Design", 2, "Test")
    );
    const Programme programme{"HBO-ICT", {courseUnit}};

    const auto coverage = programme.determineCoverage();

    ASSERT_EQ(coverage.size(), 2);
    EXPECT_TRUE(coverage.at(0).isComplete());
    EXPECT_EQ(coverage.at(1).learningOutcome().description(), "Test");
    EXPECT_TRUE(coverage.at(1).criteria().empty());
    EXPECT_FALSE(coverage.at(1).isComplete());
}

// Two criteria for one learning outcome, in the same lesson.
TEST(ProgrammeTest, CountsALessonOnceForEachLearningOutcome) {
    const auto courseUnit = makeExampleCourseUnit("A");
    static_cast<void>(courseUnit->rubric().addDimension(
        "Extra",
        "C2",
        "Text",
        1,
        4,
        "",
        {{4, "Enough"}},
        courseUnit->findLearningOutcomes({1})
    ));
    static_cast<void>(
        courseUnit->planning()
            .addLesson("Both", 3, "", courseUnit->rubric().getCriteria())
    );

    const auto coverage =
        Programme{"HBO-ICT", {courseUnit}}.determineCoverage();

    ASSERT_EQ(coverage.size(), 1);
    EXPECT_EQ(coverage.at(0).criteria().size(), 2);
    EXPECT_EQ(coverage.at(0).lessons().size(), 2);
    EXPECT_EQ(coverage.at(0).assessments().size(), 1);
}

// B reuses the learning outcome and the dimension of A, and adds a lesson.
TEST(ProgrammeTest, MergesTheCoverageOfAReusedLearningOutcome) {
    const auto origin = makeExampleCourseUnit("A");
    const auto reusing = makeEmptyCourseUnit("B");
    origin->findPart("A-LO")->reuseIn(*reusing);
    origin->findPart("A-DIM")->reuseIn(*reusing);
    static_cast<void>(
        reusing->planning()
            .addLesson("Extra", 1, "", reusing->rubric().getCriteria())
    );

    const auto coverage =
        Programme{"HBO-ICT", {origin, reusing}}.determineCoverage();

    ASSERT_EQ(coverage.size(), 1);
    EXPECT_EQ(coverage.at(0).criteria().size(), 1);
    EXPECT_EQ(coverage.at(0).lessons().size(), 2);
    EXPECT_EQ(coverage.at(0).assessments().size(), 1);
}

TEST(ProgrammeTest, GivesNoCoverageWithoutLearningOutcomes) {
    const Programme programme{"HBO-ICT", {makeEmptyCourseUnit("B")}};

    EXPECT_TRUE(programme.determineCoverage().empty());
}
