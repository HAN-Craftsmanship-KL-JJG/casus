#include "OutcomeUnit.hpp"

#include <memory>
#include <string>

#include "LearningOutcome.hpp"

namespace icde::domain {

// Unfinished instance operation from the class diagram.
// NOLINTNEXTLINE(readability-convert-member-functions-to-static)
std::shared_ptr<LearningOutcome> OutcomeUnit::addLearningOutcome(
    int /*number*/,
    const std::string& /*description*/
) {
    return {};
}

} // namespace icde::domain
