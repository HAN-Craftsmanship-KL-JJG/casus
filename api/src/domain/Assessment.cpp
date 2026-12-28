#include "Assessment.hpp"

#include <algorithm>

#include <memory>

#include "CourseUnit.hpp"
#include "CourseUnitPart.hpp"
#include "Criterion.hpp"
#include "Planning.hpp"

namespace icde::domain {

std::shared_ptr<CourseUnitPart> Assessment::copyTo(Planning& /*planning*/) {
    return {};
}

void Assessment::reuseIn(CourseUnit& /*courseUnit*/) {}

bool Assessment::assesses(const Criterion& criterion) const {
    return std::ranges::any_of(criteria_,
                               [&criterion](const auto& item) { return item.get() == &criterion; });
}

bool Assessment::includes(int week) const {
    return startWeek_ <= week && week <= deadlineWeek_;
}

} // namespace icde::domain
