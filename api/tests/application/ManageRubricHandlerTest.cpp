// Pattern: tests the Service Layer, with a Service Stub as Repository.

#include "ManageRubricHandler.hpp"

#include <gtest/gtest.h>

#include <string>
#include <vector>

#include "FakeCourseUnitRepository.hpp"
#include "InvalidInputException.hpp"
#include "NotFoundException.hpp"
#include "exampleCourseUnit.hpp"

using icde::application::ManageRubricHandler;
using icde::domain::InvalidInputException;
using icde::domain::NotFoundException;
using icde::tests::makeEmptyCourseUnit;
using icde::tests::makeExampleCourseUnit;
using Texts = std::vector<std::string>;

namespace {

constexpr int weight = 40;

class ManageRubricHandlerTest : public testing::Test {
protected:
    icde::tests::FakeCourseUnitRepository courseUnits{
        {makeExampleCourseUnit("A"), makeEmptyCourseUnit("B")}
    };
    ManageRubricHandler handler{courseUnits};
};

void addCriterion(
    ManageRubricHandler& handler,
    const std::string& courseUnitCode,
    const std::string& dimensionName,
    const std::string& code
) {
    handler.addCriterion(
        courseUnitCode,
        dimensionName,
        code,
        "Tests",
        weight,
        4,
        "",
        {{4, "Enough"}},
        {1}
    );
}

// Changes a field of the criterion of the example course unit.
bool change(
    ManageRubricHandler& handler,
    const std::string& field,
    const std::string& oldValue,
    const std::string& newValue
) {
    return handler
        .changeCriterion("A", "Design", "C1", field, oldValue, newValue);
}

} // namespace

TEST_F(ManageRubricHandlerTest, StoresANewDimensionAndCriterion) {
    handler.addDimension(
        "A",
        "Build",
        "C2",
        "Tests",
        weight,
        4,
        "",
        {{4, "Enough"}},
        {1}
    );
    addCriterion(handler, "A", "Build", "C3");

    EXPECT_EQ(courseUnits.stored(), (Texts{"A", "A"}));
}

TEST_F(ManageRubricHandlerTest, RefusesAUsedCodeAndAnUnknownDimension) {
    EXPECT_THROW(
        addCriterion(handler, "A", "Design", "C1"),
        InvalidInputException
    );
    EXPECT_THROW(
        addCriterion(handler, "A", "Unknown", "C2"),
        NotFoundException
    );
    EXPECT_THROW(
        addCriterion(handler, "Unknown", "Design", "C2"),
        NotFoundException
    );
    EXPECT_TRUE(courseUnits.stored().empty());
}

TEST_F(ManageRubricHandlerTest, ChangesOnlyADimensionOfItsOwn) {
    courseUnits.findSharedPart("A-DIM")->reuseIn(*courseUnits.find("B"));

    EXPECT_THROW(addCriterion(handler, "B", "Design", "C2"), NotFoundException);
    EXPECT_THROW(
        (
            void
        )handler.changeCriterion("B", "Design", "C1", "name", "Diagram", "New"),
        NotFoundException
    );
    // The course unit of origin may change it (BR7).
    EXPECT_TRUE(
        handler.changeCriterion("A", "Design", "C1", "name", "Diagram", "New")
    );
}

TEST_F(ManageRubricHandlerTest, RemovesACriterionThatNobodyReuses) {
    addCriterion(handler, "A", "Design", "C2");

    handler.removeCriterion("A", "Design", "C1");
    EXPECT_EQ(courseUnits.deleted(), Texts{"C1"});
    EXPECT_THROW(
        handler.removeCriterion("A", "Design", "C1"),
        NotFoundException
    );

    // From now on BR13 keeps the criteria.
    addCriterion(handler, "A", "Design", "C3");
    courseUnits.findSharedPart("A-DIM")->reuseIn(*courseUnits.find("B"));
    EXPECT_THROW(
        handler.removeCriterion("A", "Design", "C2"),
        InvalidInputException
    );
    EXPECT_EQ(courseUnits.deleted(), Texts{"C1"});
}

TEST_F(ManageRubricHandlerTest, ChangesEachFieldOfACriterion) {
    EXPECT_TRUE(change(handler, "name", "Diagram", "New"));
    EXPECT_TRUE(change(handler, "weight", "100", "40"));
    EXPECT_TRUE(change(handler, "minimumScore", "4", "6"));
    EXPECT_TRUE(change(handler, "explanation", "Old", ""));

    EXPECT_EQ(
        courseUnits.changes(),
        (Texts{
            "A-CRIT Criterion.name Diagram New",
            "A-CRIT Criterion.weight 100 40",
            "A-CRIT Criterion.minimumScore 4 6",
            "A-CRIT Criterion.explanation Old ",
        })
    );
    courseUnits.makeChangeFieldFail();
    EXPECT_FALSE(change(handler, "name", "Diagram", "New"));
}

TEST_F(ManageRubricHandlerTest, RefusesAnInvalidChange) {
    EXPECT_THROW((void)change(handler, "name", "", ""), InvalidInputException);
    EXPECT_THROW(
        (void)change(handler, "weight", "", "0"),
        InvalidInputException
    );
    EXPECT_THROW(
        (void)change(handler, "minimumScore", "", "four"),
        InvalidInputException
    );
    EXPECT_THROW(
        (void)change(handler, "code", "", "C9"),
        InvalidInputException
    );
    EXPECT_TRUE(courseUnits.changes().empty());
}
