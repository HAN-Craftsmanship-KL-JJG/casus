// Pattern: Domain Model, the result of a consistency rule (Strategy).

#include "Violation.hpp"

#include <algorithm>
#include <string>
#include <utility>
#include <vector>

#include "CourseUnitPart.hpp"
#include "Criterion.hpp"

namespace icde::domain {

Violation::Violation(
    std::string rule,
    std::vector<CourseUnitPartPtr> parts,
    std::string message,
    CriterionPtr criterion
)
    : rule_(std::move(rule)), message_(std::move(message)),
      parts_(std::move(parts)), criterion_(std::move(criterion)) {}

bool Violation::concerns(const CourseUnitPart& part) const {
    return std::ranges::any_of(parts_, [&part](const auto& item) {
        return item->isSameAs(part);
    });
}

const std::string& Violation::rule() const {
    return rule_;
}

const std::string& Violation::message() const {
    return message_;
}

const std::vector<CourseUnitPartPtr>& Violation::parts() const {
    return parts_;
}

const CriterionPtr& Violation::criterion() const {
    return criterion_;
}

} // namespace icde::domain
