// Pattern: tests the Domain Model.

#include "Programme.hpp"

#include <gtest/gtest.h>

TEST(ProgrammeTest, KeepsItsName) {
    const icde::domain::Programme programme{"HBO-ICT"};

    EXPECT_EQ(programme.name(), "HBO-ICT");
}
