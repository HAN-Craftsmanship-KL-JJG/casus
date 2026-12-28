// Pattern: Domain Model.
// Pattern: Identity Field for the id.

#include "Criterion.hpp"

#include <algorithm>
#include <string>
#include <utility>
#include <vector>

#include "LearningOutcome.hpp"
#include "Level.hpp"
#include "validation.hpp"

namespace icde::domain {

Criterion::Criterion(CriterionData data)
    : id_(std::move(data.id)), code_(std::move(data.code)),
      name_(std::move(data.name)), weight_(data.weight),
      minimumScore_(data.minimumScore),
      explanation_(std::move(data.explanation)),
      levels_(std::move(data.levels)),
      learningOutcomes_(std::move(data.learningOutcomes)) {}

bool Criterion::tests(const LearningOutcome& learningOutcome) const {
    return std::ranges::any_of(
        learningOutcomes_,
        [&learningOutcome](const auto& item) {
            return item->isSameAs(learningOutcome);
        }
    );
}

bool Criterion::isSameAs(const Criterion& other) const {
    // Two new criteria both have an empty id, but they are not the same.
    return this == &other || (!id_.empty() && id_ == other.id_);
}

void Criterion::changeName(const std::string& name) {
    requireNotEmpty("The name of the criterion", name);
    name_ = name;
}

void Criterion::changeWeight(int weight) {
    requirePositive("The weight", weight);
    weight_ = weight;
}

// The lowest score is 1, so a minimum of 1 means that every score is enough.
void Criterion::changeMinimumScore(int minimumScore) {
    requirePositive("The minimum score", minimumScore);
    minimumScore_ = minimumScore;
}

void Criterion::changeExplanation(const std::string& explanation) {
    explanation_ = explanation;
}

const std::string& Criterion::id() const {
    return id_;
}

const std::string& Criterion::code() const {
    return code_;
}

const std::string& Criterion::name() const {
    return name_;
}

int Criterion::weight() const {
    return weight_;
}

int Criterion::minimumScore() const {
    return minimumScore_;
}

const std::string& Criterion::explanation() const {
    return explanation_;
}

const std::vector<LevelPtr>& Criterion::levels() const {
    return levels_;
}

const std::vector<LearningOutcomePtr>& Criterion::learningOutcomes() const {
    return learningOutcomes_;
}

} // namespace icde::domain
