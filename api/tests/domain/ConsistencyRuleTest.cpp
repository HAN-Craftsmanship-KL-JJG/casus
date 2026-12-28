// Pattern: tests each Strategy.

#include <gtest/gtest.h>

#include <string>

#include "AssessmentKind.hpp"
#include "AssessmentLoadRule.hpp"
#include "Criterion.hpp"
#include "CriterionAssessedRule.hpp"
#include "CriterionHasLessonRule.hpp"
#include "LearningOutcomeTestedRule.hpp"
#include "LessonContributesRule.hpp"
#include "Planning.hpp"
#include "exampleCourseUnit.hpp"

using icde::domain::AssessmentKind;
using icde::tests::makeEmptyCourseUnit;
using icde::tests::makeExampleCourseUnit;

TEST(ConsistencyRuleTest, AcceptAConsistentCourseUnit) {
    const auto courseUnit = makeExampleCourseUnit("A");

    EXPECT_TRUE(
        icde::domain::LearningOutcomeTestedRule{}.check(*courseUnit).empty()
    );
    EXPECT_TRUE(
        icde::domain::LessonContributesRule{}.check(*courseUnit).empty()
    );
    EXPECT_TRUE(
        icde::domain::CriterionHasLessonRule{}.check(*courseUnit).empty()
    );
    EXPECT_TRUE(
        icde::domain::CriterionAssessedRule{}.check(*courseUnit).empty()
    );
    EXPECT_TRUE(icde::domain::AssessmentLoadRule{}.check(*courseUnit).empty());
}

TEST(LearningOutcomeTestedRuleTest, ReportsALearningOutcomeWithoutCriterion) {
    const auto courseUnit = makeEmptyCourseUnit("A");
    const auto learningOutcome = makeExampleCourseUnit("B")->findPart("B-LO");
    learningOutcome->reuseIn(*courseUnit);

    const auto violations =
        icde::domain::LearningOutcomeTestedRule{}.check(*courseUnit);

    ASSERT_EQ(violations.size(), 1);
    EXPECT_EQ(violations.at(0).rule(), "BR1");
    EXPECT_TRUE(violations.at(0).concerns(*learningOutcome));
}

TEST(LessonContributesRuleTest, ReportsOnlyTheLessonWithoutCriterion) {
    const auto courseUnit = makeExampleCourseUnit("A");
    const auto lesson =
        courseUnit->planning().addLesson("Guest lecture", 1, "", {});

    const auto violations =
        icde::domain::LessonContributesRule{}.check(*courseUnit);

    ASSERT_EQ(violations.size(), 1);
    EXPECT_EQ(violations.at(0).rule(), "BR2");
    EXPECT_TRUE(violations.at(0).concerns(*lesson));
    EXPECT_FALSE(violations.at(0).concerns(*courseUnit->findPart("A-LESSON")));
}

// A reused rubric without lessons and assessments breaks BR3 and BR4.
TEST(CriterionRulesTest, ReportACriterionWithoutLessonAndAssessment) {
    const auto courseUnit = makeEmptyCourseUnit("A");
    makeExampleCourseUnit("B")->findPart("B-DIM")->reuseIn(*courseUnit);

    const auto withoutLesson =
        icde::domain::CriterionHasLessonRule{}.check(*courseUnit);
    const auto withoutAssessment =
        icde::domain::CriterionAssessedRule{}.check(*courseUnit);

    ASSERT_EQ(withoutLesson.size(), 1);
    const icde::domain::CriterionPtr criterion =
        withoutLesson.at(0).criterion();
    EXPECT_EQ(withoutLesson.at(0).rule(), "BR3");
    EXPECT_EQ(criterion->code(), "C1");
    ASSERT_EQ(withoutAssessment.size(), 1);
    EXPECT_EQ(withoutAssessment.at(0).rule(), "BR4");
}

TEST(AssessmentLoadRuleTest, ReportsEachWeekWithMoreThanThreeAssessments) {
    const auto courseUnit = makeEmptyCourseUnit("A");
    auto& planning = courseUnit->planning();
    for (const int start : {1, 2, 3}) {
        (
            void
        )planning.addAssessment("Test", AssessmentKind::TEST, start, 4, {});
    }
    // Three in week 3 and 4 is still allowed.
    EXPECT_TRUE(icde::domain::AssessmentLoadRule{}.check(*courseUnit).empty());

    (
        void
    )planning.addAssessment("Fourth", AssessmentKind::ASSIGNMENT, 4, 4, {});
    const auto violations =
        icde::domain::AssessmentLoadRule{}.check(*courseUnit);

    ASSERT_EQ(violations.size(), 1);
    EXPECT_EQ(violations.at(0).rule(), "BR5");
    EXPECT_EQ(violations.at(0).parts().size(), 4);
    EXPECT_NE(violations.at(0).message().find("week 4"), std::string::npos);
}
