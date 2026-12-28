// Pattern: Strategy, the consistency rule for BR5 (K4).

#include "AssessmentLoadRule.hpp"

#include <algorithm>
#include <iterator>
#include <string>
#include <utility>
#include <vector>

#include "Assessment.hpp"
#include "CourseUnit.hpp"
#include "CourseUnitPart.hpp"
#include "Planning.hpp"
#include "Violation.hpp"
#include "joinTexts.hpp"

namespace icde::domain {

AssessmentLoadRule::AssessmentLoadRule(int maximum) : maximum_(maximum) {}

std::vector<Violation> AssessmentLoadRule::check(
    const CourseUnit& courseUnit
) const {
    const auto assessments = courseUnit.planning().getAssessments();
    std::vector<Violation> violations;
    for (int week = 1; week <= courseUnit.planning().numberOfWeeks(); ++week) {
        std::vector<CourseUnitPartPtr> running;
        std::ranges::copy_if(
            assessments,
            std::back_inserter(running),
            [week](const auto& assessment) {
                return assessment->includes(week);
            }
        );
        if (std::cmp_greater(running.size(), maximum_)) {
            // The names too, because UC11 shows each week with its
            // assessments (flow 6A).
            std::vector<std::string> names;
            names.reserve(running.size());
            for (const auto& assessment : running) {
                names.push_back(assessment->title());
            }
            const std::string message =
                "In week " + std::to_string(week) + " there are " +
                std::to_string(running.size()) +
                " assessments at the same time (" + joinTexts(names, ", ") +
                "), and the maximum is " + std::to_string(maximum_) + ".";
            violations.emplace_back("BR5", running, message);
        }
    }
    return violations;
}

} // namespace icde::domain
