// Pattern: tests the Domain Model.

#include "Rubric.hpp"

#include <gtest/gtest.h>

#include <map>
#include <string>
#include <vector>

#include "CourseUnit.hpp"
#include "Dimension.hpp"
#include "InvalidInputException.hpp"
#include "NotFoundException.hpp"
#include "exampleCourseUnit.hpp"

using icde::domain::InvalidInputException;
using icde::domain::NotFoundException;

namespace {

constexpr int weight = 40;

// The example course unit has the dimension Design with the criterion C1.
class RubricTest : public testing::Test {
protected:
    icde::domain::CourseUnitPtr courseUnit =
        icde::tests::makeExampleCourseUnit("A");
    icde::domain::DimensionPtr design =
        courseUnit->rubric().findDimension("Design");
};

// Adds the criterion C2 to the dimension Design.
void addCriterion(
    icde::domain::CourseUnit& courseUnit,
    const std::string& name,
    const std::map<int, std::string>& levels,
    const std::vector<int>& learningOutcomeNumbers
) {
    static_cast<void>(courseUnit.rubric().findDimension("Design")->addCriterion(
        "C2",
        name,
        weight,
        4,
        "",
        levels,
        courseUnit.findLearningOutcomes(learningOutcomeNumbers)
    ));
}

void addDimension(
    icde::domain::CourseUnit& courseUnit,
    const std::string& name,
    const std::string& criterionCode
) {
    static_cast<void>(courseUnit.rubric().addDimension(
        name,
        criterionCode,
        "Tests",
        weight,
        4,
        "",
        {{4, "Enough"}},
        courseUnit.findLearningOutcomes({1})
    ));
}

} // namespace

TEST_F(RubricTest, AddsADimensionWithItsFirstCriterion) {
    addDimension(*courseUnit, "Build", "C2");

    const auto dimension = courseUnit->rubric().findDimension("Build");
    ASSERT_NE(dimension, nullptr);
    ASSERT_EQ(dimension->criteria().size(), 1);
    const auto criterion = dimension->findCriterion("C2");
    ASSERT_NE(criterion, nullptr);
    EXPECT_EQ(criterion->weight(), 40);
    EXPECT_EQ(criterion->levels().at(0)->description(), "Enough");
    EXPECT_TRUE(criterion->tests(*courseUnit->getLearningOutcomes().at(0)));
}

TEST_F(RubricTest, RefusesAUsedOrEmptyName) {
    EXPECT_THROW(
        addDimension(*courseUnit, "Design", "C2"),
        InvalidInputException
    );
    EXPECT_THROW(addDimension(*courseUnit, " ", "C2"), InvalidInputException);
    EXPECT_THROW(
        addDimension(*courseUnit, "Build", "C1"),
        InvalidInputException
    );
    EXPECT_THROW(addDimension(*courseUnit, "Build", ""), InvalidInputException);
    EXPECT_EQ(courseUnit->rubric().listDimensions().size(), 1);
}

// Lessons find a criterion by its code, also when the dimension is reused.
TEST_F(RubricTest, KeepsTheCodesOfReusedCriteriaUnique) {
    const auto other = icde::tests::makeEmptyCourseUnit("B");
    design->reuseIn(*other);

    EXPECT_THROW(
        other->rubric().requireFreeCriterionCode("C1"),
        InvalidInputException
    );
    // Only the course unit of origin may change the dimension (BR7).
    EXPECT_EQ(other->rubric().findDimension("Design"), nullptr);
}

TEST_F(RubricTest, RefusesToReuseADimensionWithAUsedCriterionCode) {
    const auto other = icde::tests::makeExampleCourseUnit("B");

    EXPECT_THROW(design->reuseIn(*other), InvalidInputException);
    EXPECT_TRUE(other->rubric().reusedDimensions().empty());
}

// Both course units have a criterion C1, but it is not the same one.
TEST_F(RubricTest, RequiresTheCriterionItselfAndNotItsCode) {
    const auto other = icde::tests::makeExampleCourseUnit("B");
    const auto loadedAgain = icde::tests::makeExampleCourseUnit("A");

    EXPECT_THROW(
        other->rubric().requireCriteria(courseUnit->rubric().getCriteria()),
        InvalidInputException
    );
    EXPECT_NO_THROW(courseUnit->rubric().requireCriteria(
        loadedAgain->rubric().getCriteria()
    ));
}

TEST_F(RubricTest, RefusesACriterionThatIsNotComplete) {
    EXPECT_THROW(
        addCriterion(*courseUnit, "", {{4, "Enough"}}, {1}),
        InvalidInputException
    );
    EXPECT_THROW(
        addCriterion(*courseUnit, "Tests", {}, {1}),
        InvalidInputException
    );
    EXPECT_THROW(
        addCriterion(*courseUnit, "Tests", {{4, ""}}, {1}),
        InvalidInputException
    );
    EXPECT_THROW(
        addCriterion(*courseUnit, "Tests", {{0, "Nothing"}}, {1}),
        InvalidInputException
    );
    EXPECT_THROW(
        addCriterion(*courseUnit, "Tests", {{4, "Enough"}}, {}),
        InvalidInputException
    );
    EXPECT_THROW(
        addCriterion(*courseUnit, "Tests", {{4, "Enough"}}, {7}),
        InvalidInputException
    );
    EXPECT_EQ(design->criteria().size(), 1);
}

TEST_F(RubricTest, CountsALearningOutcomeThatIsGivenTwiceOnce) {
    EXPECT_EQ(courseUnit->findLearningOutcomes({1, 1}).size(), 1);
}

TEST_F(RubricTest, RemovesACriterionButNotTheLastOne) {
    addCriterion(*courseUnit, "Tests", {{4, "Enough"}}, {1});

    design->removeCriterion("C1");

    EXPECT_EQ(design->findCriterion("C1"), nullptr);
    EXPECT_THROW(design->removeCriterion("C1"), NotFoundException);
    EXPECT_THROW(design->removeCriterion("C2"), InvalidInputException);
}

TEST_F(RubricTest, FindsCriteriaByTheirCodes) {
    addCriterion(*courseUnit, "Tests", {{4, "Enough"}}, {1});
    const auto& rubric = courseUnit->rubric();

    EXPECT_EQ(rubric.findCriteria({"C2", "C1", "C2"}).size(), 2);
    EXPECT_TRUE(rubric.findCriteria({}).empty());
    EXPECT_THROW((void)rubric.findCriteria({"C9"}), InvalidInputException);
}
