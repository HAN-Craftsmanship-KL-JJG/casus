// Pattern: tests the Remote Facade.

#include "ManageRubricController.hpp"

#include <gtest/gtest.h>
#include <json/value.h>

#include <string>
#include <vector>

#include "FakeCourseUnitRepository.hpp"
#include "InvalidInputException.hpp"
#include "ManageRubricHandler.hpp"
#include "Rubric.hpp"
#include "answer.hpp"
#include "exampleCourseUnit.hpp"

using icde::domain::InvalidInputException;
using icde::rest::BadMessageException;
using Texts = std::vector<std::string>;

namespace {

constexpr int weight = 40;

class ManageRubricControllerTest : public testing::Test {
protected:
    icde::tests::FakeCourseUnitRepository courseUnits{
        {icde::tests::makeExampleCourseUnit("A")}
    };
    icde::application::ManageRubricHandler handler{courseUnits};
    icde::rest::ManageRubricController controller{handler};
};

Json::Value makeLevel(int score) {
    Json::Value level;
    level["score"] = score;
    level["description"] = "Enough";
    return level;
}

Json::Value makeCriterion(const std::string& code) {
    Json::Value criterion;
    criterion["code"] = code;
    criterion["name"] = "Tests";
    criterion["weight"] = weight;
    criterion["minimumScore"] = 4;
    criterion["explanation"] = "";
    criterion["levels"].append(makeLevel(4));
    criterion["learningOutcomeNumbers"].append(1);
    return criterion;
}

} // namespace

TEST_F(ManageRubricControllerTest, AddsADimensionAndACriterion) {
    Json::Value message;
    message["name"] = "Build";
    message["criterion"] = makeCriterion("C2");

    controller.addDimension("A", message);
    controller.addCriterion("A", "Build", makeCriterion("C3"));

    const auto dimension =
        courseUnits.find("A")->rubric().findDimension("Build");
    ASSERT_NE(dimension, nullptr);
    EXPECT_EQ(dimension->criteria().size(), 2);
    EXPECT_EQ(dimension->findCriterion("C3")->levels().at(0)->score(), 4);
    EXPECT_EQ(courseUnits.stored(), (Texts{"A", "A"}));
}

TEST_F(ManageRubricControllerTest, RefusesAMessageThatBreaksTheContract) {
    Json::Value message;
    message["name"] = "Build";
    message["criterion"] = "C2";
    EXPECT_THROW(controller.addDimension("A", message), BadMessageException);

    auto criterion = makeCriterion("C2");
    criterion["levels"] = "none";
    EXPECT_THROW(
        controller.addCriterion("A", "Design", criterion),
        BadMessageException
    );
}

TEST_F(ManageRubricControllerTest, RefusesASlashAndAScoreThatIsThereTwice) {
    EXPECT_THROW(
        controller.addCriterion("A", "Design", makeCriterion("C/2")),
        InvalidInputException
    );
    auto criterion = makeCriterion("C2");
    criterion["levels"].append(makeLevel(4));
    EXPECT_THROW(
        controller.addCriterion("A", "Design", criterion),
        InvalidInputException
    );
    EXPECT_TRUE(courseUnits.stored().empty());
}

TEST_F(ManageRubricControllerTest, ChangesAndRemovesACriterion) {
    controller.addCriterion("A", "Design", makeCriterion("C2"));
    Json::Value message;
    message["field"] = "weight";
    message["oldValue"] = "100";
    message["newValue"] = "60";

    controller.changeCriterion("A", "Design", "C1", message);
    controller.removeCriterion("A", "Design", "C1");

    EXPECT_EQ(courseUnits.changes(), Texts{"A-CRIT Criterion.weight 100 60"});
    EXPECT_EQ(courseUnits.deleted(), Texts{"C1"});
    courseUnits.makeChangeFieldFail();
    EXPECT_THROW(
        controller.changeCriterion("A", "Design", "C2", message),
        icde::rest::ConflictException
    );
}
