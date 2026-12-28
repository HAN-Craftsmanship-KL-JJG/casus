// Pattern: tests the Service Layer, with a Service Stub as Repository.

#include "ViewCoverageHandler.hpp"

#include <gtest/gtest.h>

#include <vector>

#include "FakeProgrammeRepository.hpp"
#include "InvalidInputException.hpp"
#include "NotFoundException.hpp"
#include "Programme.hpp"
#include "exampleCourseUnit.hpp"

using icde::application::ViewCoverageHandler;
using icde::domain::InvalidInputException;
using icde::domain::NotFoundException;
using icde::domain::Programme;
using icde::tests::FakeProgrammeRepository;
using icde::tests::makeEmptyCourseUnit;
using icde::tests::makeExampleCourseUnit;

TEST(ViewCoverageHandlerTest, GivesAllProgrammes) {
    FakeProgrammeRepository programmes{
        {Programme{"HBO-ICT"}, Programme{"Pabo"}}
    };
    const ViewCoverageHandler handler{programmes};

    const auto found = handler.getProgrammes();

    ASSERT_EQ(found.size(), 2);
    EXPECT_EQ(found.at(0).name(), "HBO-ICT");
    EXPECT_EQ(found.at(1).name(), "Pabo");
}

TEST(ViewCoverageHandlerTest, GivesNoProgrammesWhenThereAreNone) {
    FakeProgrammeRepository programmes{std::vector<Programme>{}};
    const ViewCoverageHandler handler{programmes};

    EXPECT_TRUE(handler.getProgrammes().empty());
}

TEST(ViewCoverageHandlerTest, GivesTheCoverageOfTheProgramme) {
    FakeProgrammeRepository programmes{
        {Programme{"HBO-ICT", {makeExampleCourseUnit("A")}}}
    };
    const ViewCoverageHandler handler{programmes};

    EXPECT_EQ(handler.getCoverage("HBO-ICT").size(), 1);
    EXPECT_THROW((void)handler.getCoverage("Unknown"), NotFoundException);
}

TEST(ViewCoverageHandlerTest, RefusesAProgrammeWithoutLearningOutcomes) {
    FakeProgrammeRepository programmes{
        {Programme{"HBO-ICT", {makeEmptyCourseUnit("B")}}}
    };
    const ViewCoverageHandler handler{programmes};

    EXPECT_THROW((void)handler.getCoverage("HBO-ICT"), InvalidInputException);
}
