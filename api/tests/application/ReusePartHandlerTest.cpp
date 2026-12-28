// Pattern: tests the Service Layer, with a Service Stub as Repository.

#include "ReusePartHandler.hpp"

#include <gtest/gtest.h>

#include <string>
#include <vector>

#include "FakeCourseUnitRepository.hpp"
#include "InvalidInputException.hpp"
#include "Lesson.hpp"
#include "NotFoundException.hpp"
#include "Planning.hpp"
#include "exampleCourseUnit.hpp"

using icde::application::ReusePartHandler;
using icde::domain::InvalidInputException;
using icde::domain::NotFoundException;
using icde::tests::FakeCourseUnitRepository;
using icde::tests::makeEmptyCourseUnit;
using icde::tests::makeExampleCourseUnit;

namespace {

// As many weeks as the example course unit, so its assessment fits.
constexpr int exampleWeeks = 8;

bool refusesReuse(ReusePartHandler& handler, const std::string& partId) {
    try {
        handler.reusePart("B", partId);
        return false;
    } catch (const InvalidInputException&) {
        return true;
    }
}

} // namespace

TEST(ReusePartHandlerTest, ShowsOnlyPartsThatTheCourseUnitDoesNotHave) {
    FakeCourseUnitRepository courseUnits{
        {makeExampleCourseUnit("A"), makeEmptyCourseUnit("B")}
    };
    ReusePartHandler handler{courseUnits};

    EXPECT_TRUE(handler.getSharedParts("A").empty());
    EXPECT_EQ(handler.getSharedParts("B").size(), 4);
    handler.reusePart("B", "A-LO");
    EXPECT_EQ(handler.getSharedParts("B").size(), 3);
}

TEST(ReusePartHandlerTest, ReusesEveryKindAsTheSameObject) {
    FakeCourseUnitRepository courseUnits{
        {makeExampleCourseUnit("A"), makeEmptyCourseUnit("B", exampleWeeks)}
    };
    ReusePartHandler handler{courseUnits};

    for (const auto* const partId :
         {"A-LO", "A-DIM", "A-LESSON", "A-ASSESSMENT"}) {
        handler.reusePart("B", partId);
        // The same object, so a change of the original is
        // visible here too (BR6).
        EXPECT_EQ(
            courseUnits.find("B")->findPart(partId),
            courseUnits.find("A")->findPart(partId)
        );
    }
    EXPECT_EQ(courseUnits.find("B")->listReusedParts().size(), 4);
    EXPECT_TRUE(courseUnits.find("B")->listOwnParts().empty());
    EXPECT_EQ(courseUnits.stored().size(), 4);
}

TEST(ReusePartHandlerTest, RefusesAnUnknownPart) {
    FakeCourseUnitRepository courseUnits{
        {makeExampleCourseUnit("A"), makeEmptyCourseUnit("B")}
    };
    ReusePartHandler handler{courseUnits};

    EXPECT_THROW(handler.reusePart("B", "gone"), NotFoundException);
    // The course unit has this one already, so nothing has to change.
    EXPECT_NO_THROW(handler.reusePart("A", "A-LESSON"));
    EXPECT_THROW(handler.reusePart("X", "A-LESSON"), NotFoundException);
    EXPECT_TRUE(courseUnits.stored().empty());
}

// Flow 4B: nothing is stored.
TEST(ReusePartHandlerTest, RefusesAPartThatBreaksARule) {
    FakeCourseUnitRepository courseUnits{
        {makeExampleCourseUnit("A"), makeExampleCourseUnit("B")}
    };
    ReusePartHandler handler{courseUnits};

    for (const auto* const partId :
         {"A-LO", "A-DIM", "A-LESSON", "A-ASSESSMENT"}) {
        EXPECT_TRUE(refusesReuse(handler, partId)) << partId;
    }
    EXPECT_TRUE(courseUnits.find("B")->listReusedParts().empty());
    EXPECT_TRUE(courseUnits.stored().empty());
}

TEST(ReusePartHandlerTest, CopiesALessonWithoutItsCriteria) {
    FakeCourseUnitRepository courseUnits{
        {makeExampleCourseUnit("A"), makeEmptyCourseUnit("B")}
    };
    ReusePartHandler handler{courseUnits};

    handler.copyPart("B", "A-LESSON");

    const auto lessons = courseUnits.find("B")->planning().ownLessons();
    ASSERT_EQ(lessons.size(), 1);
    EXPECT_EQ(lessons.at(0)->name(), "UML");
    EXPECT_TRUE(lessons.at(0)->id().empty());
    EXPECT_FALSE(lessons.at(0)->hasCriteria());
    EXPECT_FALSE(lessons.at(0)->isShared());
}

TEST(ReusePartHandlerTest, RefusesACopyThatDoesNotFit) {
    FakeCourseUnitRepository courseUnits{
        {makeExampleCourseUnit("A"), makeEmptyCourseUnit("B")}
    };
    ReusePartHandler handler{courseUnits};

    // The assessment ends in week 5, and B has 4 weeks.
    EXPECT_THROW(handler.copyPart("B", "A-ASSESSMENT"), InvalidInputException);
    // A learning outcome and a dimension cannot be copied.
    EXPECT_THROW(handler.copyPart("B", "A-LO"), InvalidInputException);
    EXPECT_THROW(handler.copyPart("B", "A-DIM"), InvalidInputException);
    EXPECT_TRUE(courseUnits.stored().empty());
}

// Flow 1A.
TEST(ReusePartHandlerTest, RemovesOnlyTheReference) {
    FakeCourseUnitRepository courseUnits{
        {makeExampleCourseUnit("A"), makeEmptyCourseUnit("B")}
    };
    ReusePartHandler handler{courseUnits};
    handler.reusePart("B", "A-LO");

    handler.removeReusedPart("B", "A-LO");

    EXPECT_EQ(courseUnits.deleted(), std::vector<std::string>{"B reuses A-LO"});
    EXPECT_TRUE(courseUnits.find("B")->listReusedParts().empty());
    EXPECT_NE(courseUnits.find("A")->findPart("A-LO"), nullptr);
}

// Flow 1A2A: the reused lesson and assessment need a criterion of the
// dimension.
TEST(ReusePartHandlerTest, KeepsADimensionThatAReusedPartNeeds) {
    FakeCourseUnitRepository courseUnits{
        {makeExampleCourseUnit("A"), makeEmptyCourseUnit("B", exampleWeeks)}
    };
    ReusePartHandler handler{courseUnits};
    handler.reusePart("B", "A-DIM");
    handler.reusePart("B", "A-LESSON");
    handler.reusePart("B", "A-ASSESSMENT");

    EXPECT_THROW(handler.removeReusedPart("B", "A-DIM"), InvalidInputException);
    handler.removeReusedPart("B", "A-LESSON");
    EXPECT_THROW(handler.removeReusedPart("B", "A-DIM"), InvalidInputException);
    handler.removeReusedPart("B", "A-ASSESSMENT");
    EXPECT_NO_THROW(handler.removeReusedPart("B", "A-DIM"));
}

TEST(ReusePartHandlerTest, RemovesNoPartThatIsNotReused) {
    FakeCourseUnitRepository courseUnits{{makeExampleCourseUnit("A")}};
    ReusePartHandler handler{courseUnits};

    EXPECT_THROW(handler.removeReusedPart("A", "A-LO"), NotFoundException);
    EXPECT_THROW(handler.removeReusedPart("X", "A-LO"), NotFoundException);
    EXPECT_TRUE(courseUnits.deleted().empty());
}
