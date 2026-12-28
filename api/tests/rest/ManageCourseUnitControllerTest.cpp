// Pattern: tests the Remote Facade.

#include "ManageCourseUnitController.hpp"

#include <gtest/gtest.h>
#include <json/value.h>

#include <string>
#include <vector>

#include "FakeCourseUnitRepository.hpp"
#include "FakeProgrammeRepository.hpp"
#include "InvalidInputException.hpp"
#include "ManageCourseUnitHandler.hpp"
#include "Programme.hpp"
#include "answer.hpp"
#include "exampleCourseUnit.hpp"

namespace {

constexpr int credits = 15;
constexpr int numberOfWeeks = 8;

class ManageCourseUnitControllerTest : public testing::Test {
protected:
    icde::tests::FakeProgrammeRepository programmes{
        {icde::domain::Programme{"HBO-ICT"}}
    };
    icde::tests::FakeCourseUnitRepository courseUnits{
        {icde::tests::makeExampleCourseUnit("A")}
    };
    icde::application::ManageCourseUnitHandler handler{programmes, courseUnits};
    icde::rest::ManageCourseUnitController controller{handler};
};

Json::Value makeMessage(const std::string& code) {
    Json::Value message;
    message["programmeName"] = "HBO-ICT";
    message["code"] = code;
    message["name"] = "Name";
    message["credits"] = credits;
    message["numberOfWeeks"] = numberOfWeeks;
    message["outcomeUnitName"] = "Design";
    message["outcomeUnitCredits"] = credits;
    return message;
}

} // namespace

TEST_F(ManageCourseUnitControllerTest, GivesACourseUnitInTheFormOfTheContract) {
    const auto json = controller.getCourseUnit("A");

    EXPECT_EQ(json["code"].asString(), "A");
    EXPECT_EQ(json["numberOfWeeks"].asInt(), 8);
    EXPECT_EQ(json["outcomeUnits"][0]["name"].asString(), "Software Design");
    EXPECT_EQ(json["learningOutcomes"][0]["number"].asInt(), 1);
    EXPECT_EQ(
        json["learningOutcomes"][0]["outcomeUnitName"].asString(),
        "Software Design"
    );
    EXPECT_FALSE(json["learningOutcomes"][0]["reused"].asBool());
    EXPECT_TRUE(json["learningOutcomes"][0]["shared"].asBool());
    const auto criterion = json["dimensions"][0]["criteria"][0];
    EXPECT_EQ(criterion["minimumScore"].asInt(), 4);
    EXPECT_EQ(criterion["levels"][0]["score"].asInt(), 10);
    EXPECT_EQ(criterion["learningOutcomeNumbers"][0].asInt(), 1);
    EXPECT_EQ(json["lessons"][0]["criterionCodes"][0].asString(), "C1");
    EXPECT_EQ(json["assessments"][0]["kind"].asString(), "ASSIGNMENT");
    EXPECT_EQ(json["assessments"][0]["deadlineWeek"].asInt(), 5);
}

TEST_F(ManageCourseUnitControllerTest, MarksAReusedPartAndGivesEmptyLists) {
    const auto courseUnit = icde::tests::makeEmptyCourseUnit("B");
    icde::tests::FakeCourseUnitRepository other{{courseUnit}};
    icde::application::ManageCourseUnitHandler otherHandler{programmes, other};
    const icde::rest::ManageCourseUnitController otherController{otherHandler};
    EXPECT_TRUE(otherController.getCourseUnit("B")["lessons"].isArray());

    // The lesson needs the criterion of the dimension (K10).
    courseUnits.findSharedPart("A-DIM")->reuseIn(*courseUnit);
    const auto lesson = courseUnits.findSharedPart("A-LESSON");
    lesson->reuseIn(*courseUnit);

    EXPECT_TRUE(
        otherController.getCourseUnit("B")["lessons"][0]["reused"].asBool()
    );
}

TEST_F(ManageCourseUnitControllerTest, ListsTheCourseUnitsOfAProgramme) {
    const auto json = controller.listCourseUnits("HBO-ICT");

    ASSERT_EQ(json.size(), 1);
    EXPECT_EQ(json[0]["credits"].asInt(), 15);
}

TEST_F(ManageCourseUnitControllerTest, ChangesOnlyAKnownField) {
    Json::Value message;
    message["field"] = "numberOfWeeks";
    message["oldValue"] = "8";
    message["newValue"] = "9";

    controller.changeCourseUnit("A", message);

    EXPECT_EQ(
        courseUnits.changes(),
        std::vector<std::string>{"A-ID CourseUnit.numberOfWeeks 8 9"}
    );
    message["field"] = "code";
    EXPECT_THROW(
        controller.changeCourseUnit("A", message),
        icde::domain::InvalidInputException
    );
}

TEST_F(ManageCourseUnitControllerTest, MakesACourseUnitFromTheMessage) {
    controller.createCourseUnit(makeMessage("NEW"));

    EXPECT_EQ(courseUnits.stored(), std::vector<std::string>{"NEW"});
    EXPECT_THROW(
        controller.createCourseUnit(makeMessage("A/B")),
        icde::domain::InvalidInputException
    );
}

TEST_F(ManageCourseUnitControllerTest, ReportsAConflict) {
    Json::Value message;
    message["field"] = "name";
    message["oldValue"] = "Old";
    message["newValue"] = "New";
    courseUnits.makeChangeFieldFail();

    EXPECT_THROW(
        controller.changeCourseUnit("A", message),
        icde::rest::ConflictException
    );
}

TEST_F(ManageCourseUnitControllerTest, AddsAndRemovesALearningOutcome) {
    Json::Value message;
    message["outcomeUnitName"] = "Software Design";
    message["number"] = 2;
    message["description"] = "Build";

    controller.addLearningOutcome("A", message);
    controller.removePart("A", "A-LESSON");

    EXPECT_EQ(
        controller.getCourseUnit("A")["learningOutcomes"][1]["description"]
            .asString(),
        "Build"
    );
    EXPECT_EQ(courseUnits.stored(), std::vector<std::string>{"A"});
    EXPECT_EQ(courseUnits.deleted(), std::vector<std::string>{"A-LESSON"});
    message["number"] = "two";
    EXPECT_THROW(
        controller.addLearningOutcome("A", message),
        icde::rest::BadMessageException
    );
}

TEST_F(ManageCourseUnitControllerTest, ReportsAConflictOnALearningOutcome) {
    Json::Value message;
    message["field"] = "number";
    message["oldValue"] = "1";
    message["newValue"] = "2";

    controller.changeLearningOutcome("A", "A-LO", message);
    EXPECT_EQ(
        courseUnits.changes(),
        std::vector<std::string>{"A-LO LearningOutcome.number 1 2"}
    );

    courseUnits.makeChangeFieldFail();
    EXPECT_THROW(
        controller.changeLearningOutcome("A", "A-LO", message),
        icde::rest::ConflictException
    );
}
