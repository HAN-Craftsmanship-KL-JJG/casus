#include "Planning.hpp"

#include <algorithm>
#include <cstddef>
#include <memory>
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
std::shared_ptr<Lesson> Planning::addLesson(
    const std::string& /*name*/,
    int /*week*/,
    const std::string& /*description*/,
    const std::vector<std::shared_ptr<Criterion>>& /*criteria*/
) {
    return {};
}

// Unfinished instance operation from the class diagram.
// NOLINTNEXTLINE(readability-convert-member-functions-to-static)
std::shared_ptr<Assessment> Planning::addAssessment(
    const std::string& /*name*/,
    AssessmentKind /*kind*/,
    int /*startWeek*/,
    int /*deadlineWeek*/,
    const std::vector<std::shared_ptr<Criterion>>& /*criteria*/
) {
    return {};
}

void Planning::reuse(const std::shared_ptr<Lesson>& /*lesson*/) {}

void Planning::reuse(const std::shared_ptr<Assessment>& /*assessment*/) {}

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
std::shared_ptr<CourseUnitPart>
// NOLINTNEXTLINE(readability-convert-member-functions-to-static)
Planning::findPart(const std::string& /*partId*/) const {
    return {};
}

std::vector<std::shared_ptr<Lesson>> Planning::getLessons() const {
    return lessons_;
}

std::vector<std::shared_ptr<Assessment>> Planning::getAssessments() const {
    return assessments_;
}

void Planning::checkWeek(int /*week*/) {}

} // namespace icde::domain
