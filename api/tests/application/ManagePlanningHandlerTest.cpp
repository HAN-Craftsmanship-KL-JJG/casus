// Pattern: tests the Service Layer, with a Service Stub as Repository.

#include "ManagePlanningHandler.hpp"

#include <gtest/gtest.h>

#include <string>
#include <vector>

#include "AssessmentLoadRule.hpp"
#include "FakeCourseUnitRepository.hpp"
#include "InvalidInputException.hpp"
#include "LessonContributesRule.hpp"
#include "NotFoundException.hpp"
#include "exampleCourseUnit.hpp"

using icde::application::ManagePlanningHandler;
using icde::domain::InvalidInputException;
using icde::domain::NotFoundException;
using icde::tests::makeEmptyCourseUnit;
using icde::tests::makeExampleCourseUnit;
using Texts = std::vector<std::string>;

namespace {

class ManagePlanningHandlerTest : public testing::Test {
protected:
    icde::tests::FakeCourseUnitRepository courseUnits{
        {makeExampleCourseUnit("A"), makeEmptyCourseUnit("B")}
    };
    icde::domain::LessonContributesRule lessonRule;
    icde::domain::AssessmentLoadRule assessmentLoadRule;
    ManagePlanningHandler handler{courseUnits, lessonRule, assessmentLoadRule};
};

} // namespace

TEST_F(ManagePlanningHandlerTest, GivesOwnAndReusedCriteria) {
    EXPECT_TRUE(handler.getCriteria("B").empty());

    courseUnits.findSharedPart("A-DIM")->reuseIn(*courseUnits.find("B"));

    ASSERT_EQ(handler.getCriteria("B").size(), 1);
    EXPECT_EQ(handler.getCriteria("B").at(0)->code(), "C1");
}

TEST_F(ManagePlanningHandlerTest, StoresALessonThatContributes) {
    const auto violations = handler.addLesson("A", "Classes", 3, "", {"C1"});

    EXPECT_TRUE(violations.empty());
    EXPECT_EQ(courseUnits.stored(), Texts{"A"});
}

// A violation is a warning, so the lesson is stored (flow 6A).
TEST_F(ManagePlanningHandlerTest, WarnsOnlyAboutTheNewLesson) {
    static_cast<void>(handler.addLesson("A", "First", 3, "", {}));

    const auto violations = handler.addLesson("A", "Second", 3, "", {});

    ASSERT_EQ(violations.size(), 1);
    EXPECT_EQ(violations.at(0).rule(), "BR2");
    EXPECT_NE(violations.at(0).message().find("Second"), std::string::npos);
    EXPECT_EQ(courseUnits.stored(), (Texts{"A", "A"}));
}

TEST_F(ManagePlanningHandlerTest, StoresNoLessonThatBreaksBR11) {
    EXPECT_THROW(
        (void)handler.addLesson("A", "Classes", 9, "", {}),
        InvalidInputException
    );
    EXPECT_THROW(
        (void)handler.addLesson("A", "Classes", 3, "", {"C9"}),
        InvalidInputException
    );
    EXPECT_THROW(
        (void)handler.addLesson("A", "", 3, "", {}),
        InvalidInputException
    );
    EXPECT_THROW(
        (void)handler.addLesson("Unknown", "Classes", 3, "", {}),
        NotFoundException
    );
    EXPECT_TRUE(courseUnits.stored().empty());
}

TEST_F(ManagePlanningHandlerTest, ChangesEachFieldOfALesson) {
    EXPECT_TRUE(handler.changeLesson("A", "A-LESSON", "name", "UML", "New"));
    EXPECT_TRUE(handler.changeLesson("A", "A-LESSON", "week", "2", "4"));
    EXPECT_TRUE(
        handler.changeLesson("A", "A-LESSON", "description", "Classes", "")
    );

    EXPECT_EQ(
        courseUnits.changes(),
        (Texts{
            "A-LESSON Lesson.name UML New",
            "A-LESSON Lesson.week 2 4",
            "A-LESSON Lesson.description Classes ",
        })
    );
    courseUnits.makeChangeFieldFail();
    EXPECT_FALSE(handler.changeLesson("A", "A-LESSON", "week", "2", "4"));
}

TEST_F(ManagePlanningHandlerTest, RefusesAnInvalidChangeOfALesson) {
    EXPECT_THROW(
        (void)handler.changeLesson("A", "A-LESSON", "week", "2", "9"),
        InvalidInputException
    );
    EXPECT_THROW(
        (void)handler.changeLesson("A", "A-LESSON", "name", "UML", " "),
        InvalidInputException
    );
    EXPECT_THROW(
        (void)handler.changeLesson("A", "A-LESSON", "shared", "no", "yes"),
        InvalidInputException
    );
    EXPECT_TRUE(courseUnits.changes().empty());
}

// Only the course unit of origin may change a lesson (BR7).
TEST_F(ManagePlanningHandlerTest, ChangesOnlyALessonOfItsOwn) {
    courseUnits.findSharedPart("A-LESSON")->reuseIn(*courseUnits.find("B"));

    EXPECT_THROW(
        (void)handler.changeLesson("B", "A-LESSON", "name", "UML", "New"),
        NotFoundException
    );
    EXPECT_THROW(
        (void)handler.changeLesson("A", "A-DIM", "name", "Design", "New"),
        NotFoundException
    );
}
