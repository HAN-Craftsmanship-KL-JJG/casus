// Pattern: tests the Service Layer, with a Service Stub as Repository.

#include "SharePartHandler.hpp"

#include <gtest/gtest.h>

#include <memory>
#include <string>
#include <vector>

#include "CourseUnitPart.hpp"
#include "Criterion.hpp"
#include "FakeCourseUnitRepository.hpp"
#include "Lesson.hpp"
#include "NotFoundException.hpp"
#include "Planning.hpp"
#include "exampleCourseUnit.hpp"

using icde::application::SharePartHandler;
using icde::domain::NotFoundException;
using icde::tests::FakeCourseUnitRepository;
using icde::tests::makeEmptyCourseUnit;
using Texts = std::vector<std::string>;

TEST(SharePartHandlerTest, SharesAPartOnce) {
    const auto courseUnit = makeEmptyCourseUnit("B");
    icde::domain::PlanningData data;
    data.lessons.push_back(
        std::make_shared<icde::domain::Lesson>(
            icde::domain::PartData{.id = "B-LESSON", .shared = false},
            "Lesson",
            1,
            "",
            std::vector<icde::domain::CriterionPtr>{}
        )
    );
    courseUnit->planning() = icde::domain::Planning{4, data};
    FakeCourseUnitRepository courseUnits{{courseUnit}};
    SharePartHandler handler{courseUnits};

    handler.share("B", "B-LESSON");
    handler.share("B", "B-LESSON");

    EXPECT_TRUE(courseUnit->findPart("B-LESSON")->isShared());
    EXPECT_EQ(
        courseUnits.changes(),
        Texts{"B-LESSON CourseUnitPart.shared false true"}
    );
    EXPECT_THROW(handler.share("B", "gone"), NotFoundException);
}
