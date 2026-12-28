// Pattern: tests the Remote Facade.

#include "CheckConsistencyController.hpp"

#include <gtest/gtest.h>
#include <json/value.h>

#include "CheckConsistencyHandler.hpp"
#include "CourseUnit.hpp"
#include "CourseUnitPart.hpp"
#include "CriterionHasLessonRule.hpp"
#include "FakeCourseUnitRepository.hpp"
#include "LearningOutcomeTestedRule.hpp"
#include "exampleCourseUnit.hpp"

TEST(CheckConsistencyControllerTest, GivesEachViolationWithItsRuleAndMessage) {
    const icde::domain::CourseUnitPtr courseUnit =
        icde::tests::makeEmptyCourseUnit("A");
    const icde::domain::CourseUnitPartPtr learningOutcome =
        icde::tests::makeExampleCourseUnit("B")->findPart("B-LO");
    learningOutcome->reuseIn(*courseUnit);
    icde::tests::FakeCourseUnitRepository courseUnits{{courseUnit}};
    const icde::domain::LearningOutcomeTestedRule rule;
    const icde::application::CheckConsistencyHandler handler{
        courseUnits,
        {&rule}
    };
    const icde::rest::CheckConsistencyController controller{handler};

    const auto json = controller.check("A");

    ASSERT_EQ(json.size(), 1);
    EXPECT_EQ(json[0]["rule"].asString(), "BR1");
    EXPECT_EQ(
        json[0]["message"].asString(),
        "Learning outcome 1 is not tested by any criterion."
    );
}

TEST(
    CheckConsistencyControllerTest,
    GivesAnEmptyArrayForAConsistentCourseUnit
) {
    icde::tests::FakeCourseUnitRepository courseUnits{
        {icde::tests::makeExampleCourseUnit("A")}
    };
    const icde::domain::CriterionHasLessonRule rule;
    const icde::application::CheckConsistencyHandler handler{
        courseUnits,
        {&rule}
    };
    const icde::rest::CheckConsistencyController controller{handler};

    const auto json = controller.check("A");

    EXPECT_TRUE(json.isArray());
    EXPECT_TRUE(json.empty());
}
