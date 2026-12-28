#include "CourseUnit.hpp"

#include <memory>
#include <string>
#include <vector>

#include "CourseUnitPart.hpp"
#include "Coverage.hpp"
#include "LearningOutcome.hpp"
#include "OutcomeUnit.hpp"

namespace icde::domain {

// Unfinished instance operation from the class diagram.
// NOLINTNEXTLINE(readability-convert-member-functions-to-static)
std::shared_ptr<OutcomeUnit> CourseUnit::addOutcomeUnit(const std::string& /*name*/,
                                                        int /*credits*/) {
    return {};
}

void CourseUnit::removeOutcomeUnit(const std::string& /*name*/) {}

// Unfinished instance operation from the class diagram.
std::shared_ptr<LearningOutcome>
// NOLINTNEXTLINE(readability-convert-member-functions-to-static)
CourseUnit::addLearningOutcome(const std::string& /*outcomeUnitName*/, int /*number*/,
                               const std::string& /*description*/) {
    return {};
}

void CourseUnit::reuse(const std::shared_ptr<LearningOutcome>& /*learningOutcome*/) {}

void CourseUnit::remove(const CourseUnitPart& /*part*/) {}

// Unfinished instance operation from the class diagram.
// NOLINTNEXTLINE(readability-convert-member-functions-to-static)
bool CourseUnit::contains(const CourseUnitPart& /*part*/) const {
    return {};
}

// Unfinished instance operation from the class diagram.
// NOLINTNEXTLINE(readability-convert-member-functions-to-static)
std::shared_ptr<CourseUnitPart> CourseUnit::findPart(const std::string& /*partId*/) const {
    return {};
}

// Unfinished instance operation from the class diagram.
std::vector<std::shared_ptr<LearningOutcome>>
// NOLINTNEXTLINE(readability-convert-member-functions-to-static)
CourseUnit::findLearningOutcomes(const std::vector<int>& /*numbers*/) const {
    return {};
}

// Unfinished instance operation from the class diagram.
// NOLINTNEXTLINE(readability-convert-member-functions-to-static)
std::vector<std::shared_ptr<LearningOutcome>> CourseUnit::getLearningOutcomes() const {
    return {};
}

// Unfinished instance operation from the class diagram.
// NOLINTNEXTLINE(readability-convert-member-functions-to-static)
std::vector<Coverage> CourseUnit::determineCoverage() const {
    return {};
}

} // namespace icde::domain
