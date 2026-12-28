// Pattern: Domain Model.
// Pattern: Identity Field for the id.

#include "OutcomeUnit.hpp"

#include <string>
#include <utility>
#include <vector>

#include "LearningOutcome.hpp"
#include "validation.hpp"

namespace icde::domain {

OutcomeUnit::OutcomeUnit(
    std::string outcomeUnitId,
    int credits,
    const std::string& name,
    std::vector<LearningOutcomePtr> learningOutcomes
)
    : id_(std::move(outcomeUnitId)), name_(name), credits_(credits),
      learningOutcomes_(std::move(learningOutcomes)) {
    requireNotEmpty("The name of the outcome unit", name);
    requirePositive("The number of credits of the outcome unit", credits);
}

// Unfinished instance operation from the class diagram.
// NOLINTNEXTLINE(readability-convert-member-functions-to-static)
LearningOutcomePtr OutcomeUnit::addLearningOutcome(
    int /*number*/,
    const std::string& /*description*/
) {
    return {};
}

const std::string& OutcomeUnit::id() const {
    return id_;
}

const std::string& OutcomeUnit::name() const {
    return name_;
}

int OutcomeUnit::credits() const {
    return credits_;
}

const std::vector<LearningOutcomePtr>& OutcomeUnit::learningOutcomes() const {
    return learningOutcomes_;
}

} // namespace icde::domain
