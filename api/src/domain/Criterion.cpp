#include "Criterion.hpp"

#include <algorithm>

#include "LearningOutcome.hpp"

namespace icde::domain {

bool Criterion::tests(const LearningOutcome& learningOutcome) const {
    return std::ranges::any_of(
        learningOutcomes_,
        [&learningOutcome](const auto& item) {
            return item.get() == &learningOutcome;
        }
    );
}

} // namespace icde::domain
