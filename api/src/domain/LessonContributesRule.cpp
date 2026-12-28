// Pattern: Strategy, the consistency rule for BR2 (K4).

#include "LessonContributesRule.hpp"

#include <string>
#include <vector>

#include "CourseUnit.hpp"
#include "CourseUnitPart.hpp"
#include "Lesson.hpp"
#include "Planning.hpp"
#include "Violation.hpp"

namespace icde::domain {

std::vector<Violation> LessonContributesRule::check(
    const CourseUnit& courseUnit
) const {
    std::vector<Violation> violations;
    for (const auto& lesson : courseUnit.planning().getLessons()) {
        if (!lesson->hasCriteria()) {
            const std::string message =
                "Lesson " + lesson->name() +
                " does not contribute to any criterion.";
            violations.push_back({"BR2", {lesson}, message});
        }
    }
    return violations;
}

} // namespace icde::domain
