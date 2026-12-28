// Pattern: tests the Remote Facade.

#include "ViewCoverageController.hpp"

#include <gtest/gtest.h>
#include <json/value.h>

#include <vector>

#include "FakeProgrammeRepository.hpp"
#include "Programme.hpp"
#include "ViewCoverageHandler.hpp"
#include "exampleCourseUnit.hpp"

using icde::application::ViewCoverageHandler;
using icde::domain::Programme;
using icde::rest::ViewCoverageController;
using icde::tests::FakeProgrammeRepository;
using icde::tests::makeExampleCourseUnit;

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

TEST(ViewCoverageControllerTest, GivesTheNumbersOfEachCoverage) {
    FakeProgrammeRepository programmes{
        {Programme{"HBO-ICT", {makeExampleCourseUnit("A")}}}
    };
    const ViewCoverageHandler handler{programmes};
    const ViewCoverageController controller{handler};

    const Json::Value json = controller.getCoverage("HBO-ICT");

    ASSERT_EQ(json.size(), 1);
    EXPECT_EQ(json[0]["learningOutcome"]["id"].asString(), "A-LO");
    EXPECT_EQ(json[0]["learningOutcome"]["number"].asInt(), 1);
    EXPECT_EQ(json[0]["learningOutcome"]["description"].asString(), "Design");
    EXPECT_EQ(json[0]["criterionCount"].asInt(), 1);
    EXPECT_EQ(json[0]["assessmentCount"].asInt(), 1);
    EXPECT_EQ(json[0]["lessonCount"].asInt(), 1);
    EXPECT_TRUE(json[0]["complete"].asBool());
}
