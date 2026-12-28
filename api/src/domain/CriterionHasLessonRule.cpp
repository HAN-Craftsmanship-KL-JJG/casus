// Pattern: Strategy, the consistency rule for BR3 (K4).

#include "CriterionHasLessonRule.hpp"

#include <algorithm>
#include <string>
#include <vector>

#include "CourseUnit.hpp"
#include "CourseUnitPart.hpp"
#include "Criterion.hpp"
#include "Lesson.hpp"
#include "Planning.hpp"
#include "Rubric.hpp"
#include "Violation.hpp"

namespace icde::domain {

std::vector<Violation> CriterionHasLessonRule::check(
    const CourseUnit& courseUnit
) const {
    const auto lessons = courseUnit.planning().getLessons();
    std::vector<Violation> violations;
    for (const CriterionPtr& criterion : courseUnit.rubric().getCriteria()) {
        const bool hasLesson =
            std::ranges::any_of(lessons, [&criterion](const auto& lesson) {
                return lesson->covers(*criterion);
            });
        if (!hasLesson) {
            const std::string message = "No lesson contributes to criterion " +
                                        criterion->code() + " " +
                                        criterion->name() + ".";
            violations.push_back({"BR3", {}, message, criterion});
        }
    }
    return violations;
}

} // namespace icde::domain
