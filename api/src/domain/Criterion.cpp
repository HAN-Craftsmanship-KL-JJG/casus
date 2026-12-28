// Pattern: Domain Model.
// Pattern: Identity Field for the id.

#include "Criterion.hpp"

#include <algorithm>
#include <string>
#include <utility>
#include <vector>

#include "LearningOutcome.hpp"
#include "Level.hpp"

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
