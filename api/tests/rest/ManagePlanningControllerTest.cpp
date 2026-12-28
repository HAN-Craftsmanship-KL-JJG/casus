// Pattern: tests the Remote Facade.

#include "ManagePlanningController.hpp"

#include <gtest/gtest.h>
#include <json/value.h>

#include <string>
#include <vector>

#include "AssessmentLoadRule.hpp"
#include "FakeCourseUnitRepository.hpp"
#include "LessonContributesRule.hpp"
#include "ManagePlanningHandler.hpp"
#include "answer.hpp"
#include "exampleCourseUnit.hpp"

using Texts = std::vector<std::string>;

namespace {

class ManagePlanningControllerTest : public testing::Test {
protected:
    icde::tests::FakeCourseUnitRepository courseUnits{
        {icde::tests::makeExampleCourseUnit("A")}
    };
    icde::domain::LessonContributesRule lessonRule;
    icde::domain::AssessmentLoadRule assessmentLoadRule;
    icde::application::ManagePlanningHandler handler{
        courseUnits,
        lessonRule,
        assessmentLoadRule
    };
    icde::rest::ManagePlanningController controller{handler};
};

Json::Value makeLesson() {
    Json::Value message;
    message["name"] = "Classes";
    message["week"] = 3;
    message["description"] = "UML";
    message["criterionCodes"] = Json::Value{Json::arrayValue};
    return message;
}

} // namespace

TEST_F(ManagePlanningControllerTest, GivesTheCriteriaInTheFormOfTheContract) {
    const auto criteria = controller.getCriteria("A");

    ASSERT_EQ(criteria.size(), 1);
    EXPECT_EQ(criteria[0]["code"].asString(), "C1");
    EXPECT_EQ(criteria[0]["learningOutcomeNumbers"][0].asInt(), 1);
}

TEST_F(ManagePlanningControllerTest, GivesTheViolationsOfANewLesson) {
    auto message = makeLesson();
    const auto violations = controller.addLesson("A", message);
    ASSERT_EQ(violations.size(), 1);
    EXPECT_EQ(violations[0]["rule"].asString(), "BR2");

    message["criterionCodes"].append("C1");
    const auto none = controller.addLesson("A", message);
    EXPECT_TRUE(none.isArray());
    EXPECT_TRUE(none.empty());
}

TEST_F(ManagePlanningControllerTest, RefusesALessonWithoutAWeek) {
    auto message = makeLesson();
    message.removeMember("week");

    EXPECT_THROW(
        (void)controller.addLesson("A", message),
        icde::rest::BadMessageException
    );
}

TEST_F(ManagePlanningControllerTest, ChangesALessonAndReportsAConflict) {
    Json::Value message;
    message["field"] = "week";
    message["oldValue"] = "2";
    message["newValue"] = "4";

    EXPECT_TRUE(controller.changeLesson("A", "A-LESSON", message).empty());
    EXPECT_EQ(courseUnits.changes(), Texts{"A-LESSON Lesson.week 2 4"});

    courseUnits.makeChangeFieldFail();
    EXPECT_THROW(
        (void)controller.changeLesson("A", "A-LESSON", message),
        icde::rest::ConflictException
    );
}

TEST_F(ManagePlanningControllerTest, AddsAnAssessmentOfAKnownKind) {
    Json::Value message;
    message["name"] = "Exam";
    message["kind"] = "TEST";
    message["startWeek"] = 2;
    message["deadlineWeek"] = 3;
    message["criterionCodes"].append("C1");

    const auto violations = controller.addAssessment("A", message);

    EXPECT_TRUE(violations.isArray());
    EXPECT_TRUE(violations.empty());
    EXPECT_EQ(courseUnits.stored(), Texts{"A"});
    message["kind"] = "QUIZ";
    EXPECT_THROW(
        (void)controller.addAssessment("A", message),
        icde::rest::BadMessageException
    );
}

TEST_F(ManagePlanningControllerTest, ChangesAnAssessmentAndReportsAConflict) {
    Json::Value message;
    message["field"] = "startWeek";
    message["oldValue"] = "3";
    message["newValue"] = "2";

    static_cast<void>(
        controller.changeAssessment("A", "A-ASSESSMENT", message)
    );
    EXPECT_EQ(
        courseUnits.changes(),
        Texts{"A-ASSESSMENT Assessment.startWeek 3 2"}
    );

    courseUnits.makeChangeFieldFail();
    EXPECT_THROW(
        (void)controller.changeAssessment("A", "A-ASSESSMENT", message),
        icde::rest::ConflictException
    );
}

TEST_F(ManagePlanningControllerTest, GivesTheViolationsOfAChangedLink) {
    const auto violations =
        controller.removeLessonCriterion("A", "A-LESSON", "C1");
    ASSERT_EQ(violations.size(), 1);
    EXPECT_EQ(violations[0]["rule"].asString(), "BR2");

    EXPECT_TRUE(controller.addLessonCriterion("A", "A-LESSON", "C1").empty());
    EXPECT_TRUE(
        controller.removeAssessmentCriterion("A", "A-ASSESSMENT", "C1").empty()
    );
    EXPECT_TRUE(
        controller.addAssessmentCriterion("A", "A-ASSESSMENT", "C1").empty()
    );
}
