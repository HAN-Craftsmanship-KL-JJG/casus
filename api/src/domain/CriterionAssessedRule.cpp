// Pattern: Strategy, the consistency rule for BR4 (K4).

#include "CriterionAssessedRule.hpp"

#include <algorithm>
#include <string>
#include <vector>

#include "Assessment.hpp"
#include "CourseUnit.hpp"
#include "CourseUnitPart.hpp"
#include "Criterion.hpp"
#include "Planning.hpp"
#include "Rubric.hpp"
#include "Violation.hpp"

namespace icde::domain {

std::vector<Violation> CriterionAssessedRule::check(
    const CourseUnit& courseUnit
) const {
    const auto assessments = courseUnit.planning().getAssessments();
    std::vector<Violation> violations;
    for (const CriterionPtr& criterion : courseUnit.rubric().getCriteria()) {
        const bool assessed = std::ranges::any_of(
            assessments,
            [&criterion](const auto& assessment) {
                return assessment->assesses(*criterion);
            }
        );
        if (!assessed) {
            const std::string message = "Criterion " + criterion->code() + " " +
                                        criterion->name() +
                                        " is not assessed in any assessment.";
            violations.push_back({"BR4", {}, message, criterion});
        }
    }
    return violations;
}

} // namespace icde::domain
