#include "LearningOutcomeTestedRule.hpp"

#include <vector>

#include "CourseUnit.hpp"
#include "Violation.hpp"

namespace icde::domain {

std::vector<Violation>
LearningOutcomeTestedRule::check(const CourseUnit& /*courseUnit*/) const {
    return {};
}

} // namespace icde::domain
