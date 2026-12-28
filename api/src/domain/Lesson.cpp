#include "Lesson.hpp"

#include <algorithm>

#include <memory>

#include "CourseUnit.hpp"
#include "CourseUnitPart.hpp"
#include "Criterion.hpp"
#include "Planning.hpp"

namespace icde::domain {

std::shared_ptr<CourseUnitPart> Lesson::copyTo(Planning& /*planning*/) {
    return {};
}

void Lesson::reuseIn(CourseUnit& /*courseUnit*/) {}

bool Lesson::hasCriteria() const {
    return !criteria_.empty();
}

bool Lesson::covers(const Criterion& criterion) const {
    return std::ranges::any_of(criteria_,
                               [&criterion](const auto& item) { return item.get() == &criterion; });
}

} // namespace icde::domain
