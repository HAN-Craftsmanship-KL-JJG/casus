// Pattern: Domain Model, Pure Fabrication that takes the dimensions out of
// CourseUnit (K9).

#include "Rubric.hpp"

#include <algorithm>
#include <cstddef>
#include <map>
#include <string>
#include <utility>
#include <vector>

#include "CourseUnitPart.hpp"
#include "Criterion.hpp"
#include "Dimension.hpp"
#include "LearningOutcome.hpp"

namespace icde::domain {

Rubric::Rubric(
    std::vector<DimensionPtr> dimensions,
    std::vector<DimensionPtr> reused
)
    : dimensions_(std::move(dimensions)), reused_(std::move(reused)) {}

// Unfinished instance operation from the class diagram.
// NOLINTNEXTLINE(readability-convert-member-functions-to-static)
DimensionPtr Rubric::addDimension(
    const std::string& /*name*/,
    const std::string& /*criterionCode*/,
    const std::string& /*criterionName*/,
    int /*weight*/,
    int /*minimumScore*/,
    const std::string& /*explanation*/,
    const std::map<int, std::string>& /*levels*/,
    const std::vector<LearningOutcomePtr>& /*learningOutcomes*/
) {
    return {};
}

void Rubric::reuse(const DimensionPtr& dimension) {
    reused_.push_back(dimension);
}

bool Rubric::remove(const CourseUnitPart& part) {
    const auto match = [&part](const auto& item) {
        return item->isSameAs(part);
    };
    std::size_t deleted = 0;
    deleted += std::erase_if(dimensions_, match);
    deleted += std::erase_if(reused_, match);
    return deleted != 0;
}

bool Rubric::contains(const CourseUnitPart& part) const {
    const auto match = [&part](const auto& item) {
        return item->isSameAs(part);
    };
    return std::ranges::any_of(dimensions_, match) ||
           std::ranges::any_of(reused_, match);
}

CourseUnitPartPtr Rubric::findPart(const std::string& partId) const {
    for (const auto& dimension : listDimensions()) {
        if (dimension->id() == partId) {
            return dimension;
        }
    }
    return nullptr;
}

// Unfinished instance operation from the class diagram.
// NOLINTNEXTLINE(readability-convert-member-functions-to-static)
DimensionPtr Rubric::findDimension(const std::string& /*name*/) const {
    return {};
}

// Unfinished instance operation from the class diagram.
std::vector<CriterionPtr>
// NOLINTNEXTLINE(readability-convert-member-functions-to-static)
Rubric::findCriteria(const std::vector<std::string>& /*codes*/) const {
    return {};
}

std::vector<CriterionPtr> Rubric::getCriteria() const {
    std::vector<CriterionPtr> criteria;
    for (const auto& dimension : listDimensions()) {
        criteria.insert(
            criteria.end(),
            dimension->criteria().begin(),
            dimension->criteria().end()
        );
    }
    return criteria;
}

std::vector<DimensionPtr> Rubric::listDimensions() const {
    auto all = dimensions_;
    all.insert(all.end(), reused_.begin(), reused_.end());
    return all;
}

const std::vector<DimensionPtr>& Rubric::ownDimensions() const {
    return dimensions_;
}

const std::vector<DimensionPtr>& Rubric::reusedDimensions() const {
    return reused_;
}

} // namespace icde::domain
