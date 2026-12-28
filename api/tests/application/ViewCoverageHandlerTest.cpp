// Pattern: tests the Service Layer, with a Service Stub as Repository.

#include "ViewCoverageHandler.hpp"

#include <gtest/gtest.h>

#include <vector>

#include "FakeProgrammeRepository.hpp"
#include "Programme.hpp"

using icde::application::ViewCoverageHandler;
using icde::domain::Programme;
using icde::tests::FakeProgrammeRepository;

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
