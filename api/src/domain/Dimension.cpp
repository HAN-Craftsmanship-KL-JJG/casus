// Pattern: Domain Model, a kind of CourseUnitPart.

#include "Dimension.hpp"

#include <map>
#include <memory>
#include <string>
#include <utility>
#include <vector>

#include "CourseUnit.hpp"
#include "CourseUnitPart.hpp"
#include "Criterion.hpp"
#include "LearningOutcome.hpp"
#include "Rubric.hpp"

namespace icde::domain {

Dimension::Dimension(
    PartData data,
    std::string name,
    std::vector<CriterionPtr> criteria
)
    : CourseUnitPart(std::move(data)), name_(std::move(name)),
      criteria_(std::move(criteria)) {}

void Dimension::reuseIn(CourseUnit& courseUnit) {
    courseUnit.rubric().reuse(
        std::static_pointer_cast<Dimension>(shared_from_this())
    );
}

std::string Dimension::kind() const {
    return "DIMENSION";
}

std::string Dimension::title() const {
    return name_;
}

const std::string& Dimension::name() const {
    return name_;
}

const std::vector<CriterionPtr>& Dimension::criteria() const {
    return criteria_;
}

// Unfinished instance operation from the class diagram.
// NOLINTNEXTLINE(readability-convert-member-functions-to-static)
CriterionPtr Dimension::addCriterion(
    const std::string& /*code*/,
    const std::string& /*name*/,
    int /*weight*/,
    int /*minimumScore*/,
    const std::string& /*explanation*/,
    const std::map<int, std::string>& /*levels*/,
    const std::vector<LearningOutcomePtr>& /*learningOutcomes*/
) {
    return {};
}

void Dimension::removeCriterion(const std::string& /*code*/) {}

} // namespace icde::domain
