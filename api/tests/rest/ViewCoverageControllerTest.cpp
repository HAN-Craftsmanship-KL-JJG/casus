// Pattern: tests the Remote Facade.

#include "ViewCoverageController.hpp"

#include <gtest/gtest.h>
#include <json/value.h>

#include <vector>

#include "FakeProgrammeRepository.hpp"
#include "Programme.hpp"
#include "ViewCoverageHandler.hpp"

using icde::application::ViewCoverageHandler;
using icde::domain::Programme;
using icde::rest::ViewCoverageController;
using icde::tests::FakeProgrammeRepository;

TEST(ViewCoverageControllerTest, GivesEachProgrammeAsAnObjectWithItsName) {
    FakeProgrammeRepository programmes{{Programme{"HBO-ICT"}}};
    const ViewCoverageHandler handler{programmes};
    const ViewCoverageController controller{handler};

    const Json::Value json = controller.getProgrammes();

    ASSERT_TRUE(json.isArray());
    ASSERT_EQ(json.size(), 1);
    EXPECT_EQ(json[0]["name"].asString(), "HBO-ICT");
}

TEST(ViewCoverageControllerTest, GivesAnEmptyArrayWhenThereAreNoProgrammes) {
    FakeProgrammeRepository programmes{std::vector<Programme>{}};
    const ViewCoverageHandler handler{programmes};
    const ViewCoverageController controller{handler};

    const Json::Value json = controller.getProgrammes();

    EXPECT_TRUE(json.isArray());
    EXPECT_TRUE(json.empty());
}
