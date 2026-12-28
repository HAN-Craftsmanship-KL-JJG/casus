#include "Dimension.hpp"

#include <map>
#include <string>
#include <vector>

#include "CourseUnit.hpp"
#include "Criterion.hpp"
#include "LearningOutcome.hpp"

namespace icde::domain {

void Dimension::reuseIn(CourseUnit& /*courseUnit*/) {}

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
