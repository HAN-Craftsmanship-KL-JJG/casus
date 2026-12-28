// Pattern: tests the Service Layer, with a Service Stub as Repository.

#include "ManagePlanningHandler.hpp"

#include <gtest/gtest.h>

#include <string>
#include <vector>

#include "Assessment.hpp"
#include "AssessmentKind.hpp"
#include "AssessmentLoadRule.hpp"
#include "FakeCourseUnitRepository.hpp"
#include "InvalidInputException.hpp"
#include "Lesson.hpp"
#include "LessonContributesRule.hpp"
#include "NotFoundException.hpp"
#include "Planning.hpp"
#include "exampleCourseUnit.hpp"

using icde::application::ManagePlanningHandler;
using icde::domain::AssessmentKind;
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
    // The lesson needs the criterion of the dimension (K10).
    courseUnits.findSharedPart("A-DIM")->reuseIn(*courseUnits.find("B"));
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

// The example course unit has an assessment in week 3 to 5.
TEST_F(ManagePlanningHandlerTest, WarnsAboutEachWeekWithTooManyAssessments) {
    const auto add = [this](const std::string& name) {
        return handler
            .addAssessment("A", name, AssessmentKind::TEST, 3, 4, {"C1"});
    };
    EXPECT_TRUE(add("Second").empty());
    EXPECT_TRUE(add("Third").empty());

    const auto violations = add("Fourth");

    ASSERT_EQ(violations.size(), 2);
    EXPECT_EQ(violations.at(0).rule(), "BR5");
    EXPECT_NE(
        violations.at(0).message().find("Case, Second, Third, Fourth"),
        std::string::npos
    );
    EXPECT_EQ(courseUnits.stored(), (Texts{"A", "A", "A"}));
}

TEST_F(ManagePlanningHandlerTest, StoresNoAssessmentThatBreaksBR14) {
    // Tells if the handler refuses the assessment.
    const auto refuses = [this](
                             const std::string& name,
                             int startWeek,
                             const std::string& criterionCode
                         ) {
        try {
            static_cast<void>(handler.addAssessment(
                "A",
                name,
                AssessmentKind::TEST,
                startWeek,
                4,
                {criterionCode}
            ));
            return false;
        } catch (const InvalidInputException&) {
            return true;
        }
    };
    EXPECT_TRUE(refuses("", 2, "C1"));
    EXPECT_TRUE(refuses("Exam", 0, "C1"));
    EXPECT_TRUE(refuses("Exam", 9, "C1"));
    EXPECT_TRUE(refuses("Exam", 2, "C9"));
    EXPECT_TRUE(courseUnits.stored().empty());
}

TEST_F(ManagePlanningHandlerTest, ChangesEachFieldOfAnAssessment) {
    const std::string partId = "A-ASSESSMENT";
    EXPECT_TRUE(handler.changeAssessment("A", partId, "name", "Case", "New"));
    EXPECT_TRUE(handler.changeAssessment("A", partId, "startWeek", "3", "2"));
    EXPECT_TRUE(
        handler.changeAssessment("A", partId, "deadlineWeek", "5", "6")
    );

    EXPECT_EQ(
        courseUnits.changes(),
        (Texts{
            "A-ASSESSMENT Assessment.name Case New",
            "A-ASSESSMENT Assessment.startWeek 3 2",
            "A-ASSESSMENT Assessment.deadlineWeek 5 6",
        })
    );
    courseUnits.makeChangeFieldFail();
    EXPECT_FALSE(handler.changeAssessment("A", partId, "startWeek", "3", "2"));
}

TEST_F(ManagePlanningHandlerTest, RefusesAnInvalidChangeOfAnAssessment) {
    const std::string partId = "A-ASSESSMENT";
    EXPECT_THROW(
        (void)handler.changeAssessment("A", partId, "startWeek", "3", "6"),
        InvalidInputException
    );
    EXPECT_THROW(
        (void)handler.changeAssessment("A", partId, "kind", "TEST", "OTHER"),
        InvalidInputException
    );
    EXPECT_THROW(
        (void)handler.changeAssessment("A", "A-LESSON", "name", "UML", "New"),
        NotFoundException
    );
    EXPECT_TRUE(courseUnits.changes().empty());
}

// A copy starts without criteria, so its lesson breaks BR2 at first.
TEST_F(ManagePlanningHandlerTest, LinksACriterionToALesson) {
    EXPECT_EQ(handler.removeLessonCriterion("A", "A-LESSON", "C1").size(), 1);
    EXPECT_TRUE(handler.addLessonCriterion("A", "A-LESSON", "C1").empty());
    // A second time changes nothing (K12).
    EXPECT_TRUE(handler.addLessonCriterion("A", "A-LESSON", "C1").empty());

    const auto lesson =
        courseUnits.find("A")->planning().findOwnLesson("A-LESSON");
    EXPECT_EQ(lesson->criteria().size(), 1);
    EXPECT_EQ(
        courseUnits.changes(),
        (Texts{
            "A-LESSON unlink A-CRIT",
            "A-LESSON link A-CRIT",
            "A-LESSON link A-CRIT",
        })
    );
}

TEST_F(ManagePlanningHandlerTest, LinksACriterionToAnAssessment) {
    const std::string partId = "A-ASSESSMENT";
    static_cast<void>(handler.removeAssessmentCriterion("A", partId, "C1"));
    const auto assessment =
        courseUnits.find("A")->planning().findOwnAssessment(partId);
    EXPECT_TRUE(assessment->criteria().empty());

    static_cast<void>(handler.addAssessmentCriterion("A", partId, "C1"));
    EXPECT_EQ(assessment->criteria().size(), 1);
    EXPECT_EQ(
        courseUnits.changes(),
        (Texts{"A-ASSESSMENT unlink A-CRIT", "A-ASSESSMENT link A-CRIT"})
    );
}

// Only an own part, and only a criterion of the same course unit
// (BR7, BR11, BR14).
TEST_F(ManagePlanningHandlerTest, RefusesALinkThatDoesNotFit) {
    courseUnits.findSharedPart("A-DIM")->reuseIn(*courseUnits.find("B"));
    courseUnits.findSharedPart("A-LESSON")->reuseIn(*courseUnits.find("B"));

    EXPECT_THROW(
        (void)handler.addLessonCriterion("A", "A-LESSON", "C9"),
        InvalidInputException
    );
    EXPECT_THROW(
        (void)handler.addAssessmentCriterion("A", "A-ASSESSMENT", "C9"),
        InvalidInputException
    );
    EXPECT_THROW(
        (void)handler.removeLessonCriterion("B", "A-LESSON", "C1"),
        NotFoundException
    );
    EXPECT_THROW(
        (void)handler.removeAssessmentCriterion("A", "A-LESSON", "C1"),
        NotFoundException
    );
    EXPECT_TRUE(courseUnits.changes().empty());
}
