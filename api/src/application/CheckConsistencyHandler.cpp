// Pattern: Service Layer and GRASP Controller, for UC05 (K1).
// Pattern: Strategy, this handler runs all rules (K4).

#include "CheckConsistencyHandler.hpp"

#include <string>
#include <utility>
#include <vector>

#include "ConsistencyRule.hpp"
#include "CourseUnitRepository.hpp"
#include "InvalidInputException.hpp"
#include "Violation.hpp"
#include "findCourseUnit.hpp"

namespace icde::application {

CheckConsistencyHandler::CheckConsistencyHandler(
    domain::CourseUnitRepository& courseUnits,
    std::vector<const domain::ConsistencyRule*> rules
)
    : courseUnits_(&courseUnits), rules_(std::move(rules)) {}

std::vector<domain::Violation> CheckConsistencyHandler::check(
    const std::string& courseUnitCode
) const {
    const auto courseUnit = findCourseUnit(*courseUnits_, courseUnitCode);
    // Without learning outcomes there is nothing to check (flow 2A).
    // An empty list would then look as if the course unit is correct.
    if (courseUnit->getLearningOutcomes().empty()) {
        throw domain::InvalidInputException{
            "The course unit has no learning outcomes."
        };
    }
    std::vector<domain::Violation> violations;
    for (const auto* const rule : rules_) {
        const auto found = rule->check(*courseUnit);
        violations.insert(violations.end(), found.begin(), found.end());
    }
    return violations;
}

} // namespace icde::application
