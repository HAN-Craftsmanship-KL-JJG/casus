#include "Rubric.hpp"

#include <algorithm>
#include <cstddef>
#include <map>
#include <memory>
#include <string>
#include <vector>

#include "CourseUnitPart.hpp"
#include "Criterion.hpp"
#include "Dimension.hpp"
#include "LearningOutcome.hpp"

namespace icde::domain {

// Unfinished instance operation from the class diagram.
std::shared_ptr<Dimension>
// NOLINTNEXTLINE(readability-convert-member-functions-to-static)
Rubric::addDimension(const std::string& /*name*/, const std::string& /*criterionCode*/,
                     const std::string& /*criterionName*/, int /*weight*/, int /*minimumScore*/,
                     const std::string& /*explanation*/,
                     const std::map<int, std::string>& /*levels*/,
                     const std::vector<std::shared_ptr<LearningOutcome>>& /*learningOutcomes*/) {
    return {};
}

void Rubric::reuse(const std::shared_ptr<Dimension>& /*dimension*/) {}

bool Rubric::remove(const CourseUnitPart& part) {
    const auto match = [&part](const auto& item) { return item.get() == &part; };
    std::size_t removed = 0;
    removed += std::erase_if(dimensions_, match);
    removed += std::erase_if(reused_, match);
    return removed != 0;
}

bool Rubric::contains(const CourseUnitPart& part) const {
    const auto match = [&part](const auto& item) { return item.get() == &part; };
    return std::ranges::any_of(dimensions_, match) || std::ranges::any_of(reused_, match);
}

// Unfinished instance operation from the class diagram.
// NOLINTNEXTLINE(readability-convert-member-functions-to-static)
std::shared_ptr<CourseUnitPart> Rubric::findPart(const std::string& /*partId*/) const {
    return {};
}

// Unfinished instance operation from the class diagram.
// NOLINTNEXTLINE(readability-convert-member-functions-to-static)
std::shared_ptr<Dimension> Rubric::findDimension(const std::string& /*name*/) const {
    return {};
}

// Unfinished instance operation from the class diagram.
std::vector<std::shared_ptr<Criterion>>
// NOLINTNEXTLINE(readability-convert-member-functions-to-static)
Rubric::findCriteria(const std::vector<std::string>& /*codes*/) const {
    return {};
}

// Unfinished instance operation from the class diagram.
// NOLINTNEXTLINE(readability-convert-member-functions-to-static)
std::vector<std::shared_ptr<Criterion>> Rubric::getCriteria() const {
    return {};
}

} // namespace icde::domain
