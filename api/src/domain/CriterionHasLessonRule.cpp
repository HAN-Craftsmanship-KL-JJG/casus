#include "CriterionHasLessonRule.hpp"

#include <vector>

#include "CourseUnit.hpp"
#include "Violation.hpp"

namespace icde::domain {

std::vector<Violation> CriterionHasLessonRule::check(const CourseUnit& /*courseUnit*/) const {
    return {};
}

} // namespace icde::domain
