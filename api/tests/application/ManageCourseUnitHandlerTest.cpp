// Pattern: tests the Service Layer, with a Service Stub as Repository.

#include "ManageCourseUnitHandler.hpp"

#include <gtest/gtest.h>

#include <string>
#include <vector>

#include "FakeCourseUnitRepository.hpp"
#include "FakeProgrammeRepository.hpp"
#include "InvalidInputException.hpp"
#include "NotFoundException.hpp"
#include "Programme.hpp"
#include "exampleCourseUnit.hpp"

using icde::application::ManageCourseUnitHandler;
using icde::domain::InvalidInputException;
using icde::domain::NotFoundException;
using icde::tests::makeEmptyCourseUnit;
using icde::tests::makeExampleCourseUnit;
using Texts = std::vector<std::string>;

namespace {

constexpr int credits = 15;
constexpr int numberOfWeeks = 8;

class ManageCourseUnitHandlerTest : public testing::Test {
protected:
    icde::tests::FakeProgrammeRepository programmes{
        {icde::domain::Programme{"HBO-ICT"}, icde::domain::Programme{"Other"}}
    };
    icde::tests::FakeCourseUnitRepository courseUnits{
        {makeExampleCourseUnit("A"), makeEmptyCourseUnit("B")}
    };
    ManageCourseUnitHandler handler{programmes, courseUnits};
};

} // namespace

TEST_F(ManageCourseUnitHandlerTest, StoresANewCourseUnit) {
    handler.createCourseUnit(
        "HBO-ICT",
        "NEW",
        "Name",
        credits,
        numberOfWeeks,
        "Design",
        credits
    );

    EXPECT_EQ(courseUnits.stored(), Texts{"NEW"});
}

TEST_F(ManageCourseUnitHandlerTest, RefusesAUsedCodeAndAnUnknownProgramme) {
    EXPECT_THROW(
        handler.createCourseUnit(
            "HBO-ICT",
            "A",
            "Name",
            credits,
            numberOfWeeks,
            "Design",
            credits
        ),
        InvalidInputException
    );
    EXPECT_THROW(
        handler.createCourseUnit(
            "Unknown",
            "NEW",
            "Name",
            credits,
            numberOfWeeks,
            "Design",
            credits
        ),
        NotFoundException
    );
    EXPECT_TRUE(courseUnits.stored().empty());
}

TEST_F(ManageCourseUnitHandlerTest, ListsTheCourseUnitsOfOneProgramme) {
    EXPECT_EQ(handler.listCourseUnits("HBO-ICT").size(), 2);
    EXPECT_TRUE(handler.listCourseUnits("Other").empty());
    EXPECT_THROW((void)handler.listCourseUnits("Unknown"), NotFoundException);
}

TEST_F(ManageCourseUnitHandlerTest, ChangesOneField) {
    EXPECT_TRUE(handler.changeCourseUnit("A", "numberOfWeeks", "8", "10"));

    EXPECT_EQ(
        courseUnits.changes(),
        Texts{"A-ID CourseUnit.numberOfWeeks 8 10"}
    );
    // The operation save would write the whole course unit and undo
    // the changes of others.
    EXPECT_TRUE(courseUnits.stored().empty());
}

TEST_F(ManageCourseUnitHandlerTest, ReportsThatAnotherUserWasFirst) {
    courseUnits.makeChangeFieldFail();

    EXPECT_FALSE(handler.changeCourseUnit("A", "name", "Old", "New"));
}

TEST_F(ManageCourseUnitHandlerTest, RefusesAnInvalidNewValue) {
    EXPECT_THROW(
        (void)handler.changeCourseUnit("A", "name", "Example", " "),
        InvalidInputException
    );
    EXPECT_THROW(
        (void)handler.changeCourseUnit("A", "credits", "15", "15x"),
        InvalidInputException
    );
    EXPECT_THROW(
        (void)handler.changeCourseUnit("A", "code", "A", "C"),
        InvalidInputException
    );
    EXPECT_TRUE(courseUnits.changes().empty());
}

TEST_F(ManageCourseUnitHandlerTest, AddsAndDeletesAnOutcomeUnit) {
    handler.addOutcomeUnit("B", "Extra", 4);
    handler.removeOutcomeUnit("B", "Basics");

    EXPECT_EQ(courseUnits.stored(), Texts{"B"});
    EXPECT_EQ(courseUnits.deleted(), Texts{"Basics"});
}

TEST_F(
    ManageCourseUnitHandlerTest,
    DeletesACourseUnitOnlyWhenNobodyReusesItsParts
) {
    // The lesson needs the criterion of the dimension (K10).
    courseUnits.findSharedPart("A-DIM")->reuseIn(*courseUnits.find("B"));
    const auto lesson = courseUnits.findSharedPart("A-LESSON");
    lesson->reuseIn(*courseUnits.find("B"));

    EXPECT_THROW(handler.removeCourseUnit("A"), InvalidInputException);
    EXPECT_TRUE(courseUnits.deleted().empty());

    handler.removeCourseUnit("B");
    EXPECT_EQ(courseUnits.deleted(), Texts{"B"});
}

TEST_F(ManageCourseUnitHandlerTest, StoresANewLearningOutcome) {
    handler.addLearningOutcome("B", "Basics", 1, "Program");

    EXPECT_EQ(courseUnits.stored(), Texts{"B"});
    EXPECT_THROW(
        handler.addLearningOutcome("B", "Basics", 1, "Again"),
        InvalidInputException
    );
    EXPECT_THROW(
        handler.addLearningOutcome("Unknown", "Basics", 2, "Program"),
        NotFoundException
    );
    EXPECT_EQ(courseUnits.stored(), Texts{"B"});
}

TEST_F(ManageCourseUnitHandlerTest, ChangesOneFieldOfALearningOutcome) {
    EXPECT_TRUE(handler.changeLearningOutcome("A", "A-LO", "number", "1", "2"));
    EXPECT_TRUE(
        handler
            .changeLearningOutcome("A", "A-LO", "description", "Design", "Draw")
    );

    EXPECT_EQ(
        courseUnits.changes(),
        (Texts{
            "A-LO LearningOutcome.number 1 2",
            "A-LO LearningOutcome.description Design Draw",
        })
    );
    EXPECT_TRUE(courseUnits.stored().empty());
}

TEST_F(ManageCourseUnitHandlerTest, RefusesAnInvalidChangeOfALearningOutcome) {
    EXPECT_THROW(
        (void)handler
            .changeLearningOutcome("A", "A-LO", "description", "Design", ""),
        InvalidInputException
    );
    EXPECT_THROW(
        (void)handler.changeLearningOutcome("A", "A-LO", "number", "1", "x"),
        InvalidInputException
    );
    EXPECT_THROW(
        (void)handler.changeLearningOutcome("A", "A-LO", "shared", "1", "2"),
        InvalidInputException
    );
    // A lesson is a part, but not a learning outcome.
    EXPECT_THROW(
        (void)
            handler.changeLearningOutcome("A", "A-LESSON", "number", "1", "2"),
        NotFoundException
    );
    EXPECT_TRUE(courseUnits.changes().empty());
}

TEST_F(ManageCourseUnitHandlerTest, RemovesAPart) {
    handler.removePart("A", "A-DIM");
    handler.removePart("A", "A-LO");

    EXPECT_EQ(courseUnits.deleted(), (Texts{"A-DIM", "A-LO"}));
    EXPECT_THROW(handler.removePart("A", "A-LO"), NotFoundException);
}

TEST_F(ManageCourseUnitHandlerTest, KeepsAPartThatAnotherCourseUnitReuses) {
    // The lesson needs the criterion of the dimension (K10).
    courseUnits.findSharedPart("A-DIM")->reuseIn(*courseUnits.find("B"));
    courseUnits.findSharedPart("A-LESSON")->reuseIn(*courseUnits.find("B"));

    // The course unit of origin cannot remove it (BR13), and the other
    // course unit does not own it (BR7).
    EXPECT_THROW(handler.removePart("A", "A-LESSON"), InvalidInputException);
    EXPECT_THROW(handler.removePart("B", "A-LESSON"), InvalidInputException);
    EXPECT_TRUE(courseUnits.deleted().empty());
}
