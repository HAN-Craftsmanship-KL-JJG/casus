// Pattern: tests the Domain Model.

#include "Programme.hpp"

#include <gtest/gtest.h>

#include "Planning.hpp"
#include "Rubric.hpp"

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
