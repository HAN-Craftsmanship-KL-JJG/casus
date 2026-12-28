#include "Planning.hpp"

#include <algorithm>
#include <cstddef>
#include <string>
#include <vector>

#include "Assessment.hpp"
#include "AssessmentKind.hpp"
#include "CourseUnitPart.hpp"
#include "Criterion.hpp"
#include "Lesson.hpp"

namespace icde::domain {

// Unfinished instance operation from the class diagram.
// NOLINTNEXTLINE(readability-convert-member-functions-to-static)
LessonPtr Planning::addLesson(
    const std::string& /*name*/,
    int /*week*/,
    const std::string& /*description*/,
    const std::vector<CriterionPtr>& /*criteria*/
) {
    return {};
}

// Unfinished instance operation from the class diagram.
// NOLINTNEXTLINE(readability-convert-member-functions-to-static)
AssessmentPtr Planning::addAssessment(
    const std::string& /*name*/,
    AssessmentKind /*kind*/,
    int /*startWeek*/,
    int /*deadlineWeek*/,
    const std::vector<CriterionPtr>& /*criteria*/
) {
    return {};
}

void Planning::reuse(const LessonPtr& /*lesson*/) {}

void Planning::reuse(const AssessmentPtr& /*assessment*/) {}

bool Planning::remove(const CourseUnitPart& part) {
    const auto match = [&part](const auto& item) {
        return item.get() == &part;
    };
    std::size_t removed = 0;
    removed += std::erase_if(lessons_, match);
    removed += std::erase_if(assessments_, match);
    removed += std::erase_if(reusedLessons_, match);
    removed += std::erase_if(reusedAssessments_, match);
    return removed != 0;
}

bool Planning::contains(const CourseUnitPart& part) const {
    const auto match = [&part](const auto& item) {
        return item.get() == &part;
    };
    return std::ranges::any_of(lessons_, match) ||
           std::ranges::any_of(assessments_, match) ||
           std::ranges::any_of(reusedLessons_, match) ||
           std::ranges::any_of(reusedAssessments_, match);
}

// Unfinished instance operation from the class diagram.
// NOLINTNEXTLINE(readability-convert-member-functions-to-static)
CourseUnitPartPtr Planning::findPart(const std::string& /*partId*/) const {
    return {};
}

std::vector<LessonPtr> Planning::getLessons() const {
    return lessons_;
}

std::vector<AssessmentPtr> Planning::getAssessments() const {
    return assessments_;
}

void Planning::checkWeek(int /*week*/) {}

} // namespace icde::domain
