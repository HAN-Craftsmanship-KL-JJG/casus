#include "Violation.hpp"

#include <algorithm>

#include "CourseUnitPart.hpp"

namespace icde::domain {

bool Violation::concerns(const CourseUnitPart& part) const {
    return std::ranges::any_of(parts_, [&part](const auto& item) {
        return item.get() == &part;
    });
}

} // namespace icde::domain
