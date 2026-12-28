// Pattern: tests the Remote Facade.

#include "ReusePartController.hpp"

#include <gtest/gtest.h>
#include <json/value.h>

#include "FakeCourseUnitRepository.hpp"
#include "Planning.hpp"
#include "ReusePartHandler.hpp"
#include "answer.hpp"
#include "exampleCourseUnit.hpp"

namespace {

class ReusePartControllerTest : public testing::Test {
protected:
    icde::tests::FakeCourseUnitRepository courseUnits{{
        icde::tests::makeExampleCourseUnit("A"),
        icde::tests::makeEmptyCourseUnit("B"),
    }};
    icde::application::ReusePartHandler handler{courseUnits};
    icde::rest::ReusePartController controller{handler};
};

} // namespace

TEST_F(ReusePartControllerTest, GivesTheSharedPartsAsAnArray) {
    EXPECT_EQ(controller.getSharedParts("B").size(), 4);

    const auto none = controller.getSharedParts("A");
    EXPECT_TRUE(none.isArray());
    EXPECT_TRUE(none.empty());
}

TEST_F(ReusePartControllerTest, CopiesThePartOfTheMessage) {
    Json::Value message;
    message["partId"] = "A-LESSON";

    controller.copyPart("B", message);

    EXPECT_EQ(courseUnits.find("B")->planning().ownLessons().size(), 1);
}

TEST_F(ReusePartControllerTest, AddsAndRemovesAReference) {
    controller.reusePart("B", "A-LO");
    EXPECT_EQ(courseUnits.find("B")->listReusedParts().size(), 1);

    controller.removeReusedPart("B", "A-LO");
    EXPECT_TRUE(courseUnits.find("B")->listReusedParts().empty());
}

TEST_F(ReusePartControllerTest, RefusesAMessageWithoutThePart) {
    EXPECT_THROW(
        controller.copyPart("B", Json::Value{Json::objectValue}),
        icde::rest::BadMessageException
    );
}
