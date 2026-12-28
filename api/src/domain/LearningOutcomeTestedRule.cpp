// Pattern: Strategy, the consistency rule for BR1 (K4).

#include "LearningOutcomeTestedRule.hpp"

#include <algorithm>
#include <string>
#include <vector>

#include "CourseUnit.hpp"
#include "CourseUnitPart.hpp"
#include "Criterion.hpp"
#include "LearningOutcome.hpp"
#include "Rubric.hpp"
#include "Violation.hpp"

namespace icde::domain {

std::vector<Violation> LearningOutcomeTestedRule::check(
    const CourseUnit& courseUnit
) const {
    const auto criteria = courseUnit.rubric().getCriteria();
    std::vector<Violation> violations;
    for (const auto& learningOutcome : courseUnit.getLearningOutcomes()) {
        const bool tested = std::ranges::any_of(
            criteria,
            [&learningOutcome](const CriterionPtr& criterion) {
                return criterion->tests(*learningOutcome);
            }
        );
        if (!tested) {
            const std::string message =
                "Learning outcome " +
                std::to_string(learningOutcome->number()) +
                " is not tested by any criterion.";
            violations.push_back({"BR1", {learningOutcome}, message});
        }
    }
    return violations;
}

} // namespace icde::domain
