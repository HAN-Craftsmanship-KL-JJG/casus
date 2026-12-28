#include "AssessmentLoadRule.hpp"

#include <vector>

#include "CourseUnit.hpp"
#include "Violation.hpp"

namespace icde::domain {

std::vector<Violation>
AssessmentLoadRule::check(const CourseUnit& /*courseUnit*/) const {
    return {};
}

} // namespace icde::domain
