// Pattern: tests the Service Layer with a Strategy of its own, and a Service
// Stub as Repository.

#include "CheckConsistencyHandler.hpp"

#include <gtest/gtest.h>

#include <vector>

#include "ConsistencyRule.hpp"
#include "CourseUnit.hpp"
#include "FakeCourseUnitRepository.hpp"
#include "InvalidInputException.hpp"
#include "NotFoundException.hpp"
#include "Violation.hpp"
#include "exampleCourseUnit.hpp"

using icde::application::CheckConsistencyHandler;
using icde::domain::Violation;
using icde::tests::FakeCourseUnitRepository;

namespace {

// A rule that the handler does not know: it works without a change
// of the handler (K4).
class AlwaysBrokenRule : public icde::domain::ConsistencyRule {
public:
    [[nodiscard]] std::vector<Violation> check(
        const icde::domain::CourseUnit& courseUnit
    ) const override {
        return {Violation{"TEST", {}, courseUnit.code()}};
    }
};

} // namespace

TEST(CheckConsistencyHandlerTest, CollectsTheViolationsOfAllRules) {
    FakeCourseUnitRepository courseUnits{
        {icde::tests::makeExampleCourseUnit("A")}
    };
    const AlwaysBrokenRule first;
    const AlwaysBrokenRule second;
    const CheckConsistencyHandler handler{courseUnits, {&first, &second}};

    const auto violations = handler.check("A");

    ASSERT_EQ(violations.size(), 2);
    EXPECT_EQ(violations.at(0).message(), "A");
}

TEST(CheckConsistencyHandlerTest, RefusesACourseUnitWithoutLearningOutcomes) {
    FakeCourseUnitRepository courseUnits{
        {icde::tests::makeEmptyCourseUnit("A")}
    };
    const CheckConsistencyHandler handler{courseUnits, {}};

    EXPECT_THROW((void)handler.check("A"), icde::domain::InvalidInputException);
    EXPECT_THROW((void)handler.check("X"), icde::domain::NotFoundException);
}
