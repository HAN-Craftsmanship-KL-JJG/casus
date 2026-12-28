// Pattern: Domain Model, Creator of its learning outcomes (K7).
// Pattern: Identity Field for the id.

#include "OutcomeUnit.hpp"

#include <memory>
#include <string>
#include <utility>
#include <vector>

#include "CourseUnitPart.hpp"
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

// OutcomeUnit makes the learning outcome, because it holds its learning
// outcomes (Creator, design choice K7).
// CourseUnit checks that the number is unique, because it knows all
// outcome units (Information Expert).
LearningOutcomePtr OutcomeUnit::addLearningOutcome(
    int number,
    const std::string& description
) {
    auto learningOutcome =
        std::make_shared<LearningOutcome>(PartData{}, number, description);
    learningOutcomes_.push_back(learningOutcome);
    return learningOutcome;
}

bool OutcomeUnit::remove(const CourseUnitPart& part) {
    return std::erase_if(learningOutcomes_, [&part](const auto& item) {
               return item->isSameAs(part);
           }) != 0;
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
