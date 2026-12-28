#include "CheckConsistencyHandler.hpp"

#include <string>
#include <utility>
#include <vector>

#include "ConsistencyRule.hpp"
#include "CourseUnitRepository.hpp"
#include "Violation.hpp"

namespace icde::application {

CheckConsistencyHandler::CheckConsistencyHandler(domain::CourseUnitRepository& courseUnits,
                                                 std::vector<const domain::ConsistencyRule*> rules)
    : courseUnits_(&courseUnits), rules_(std::move(rules)) {}

std::vector<domain::Violation>
CheckConsistencyHandler::check(const std::string& courseUnitCode) const {
    [[maybe_unused]] const auto found = courseUnits_->find(courseUnitCode);
    return {};
}

} // namespace icde::application
