// Pattern: Domain Model, Creator of lessons and assessments (K7).
// Pattern: Pure Fabrication that takes them out of CourseUnit (K9).

#include "Planning.hpp"

#include <algorithm>
#include <cstddef>
#include <memory>
#include <string>
#include <utility>
#include <vector>

#include "Assessment.hpp"
#include "AssessmentKind.hpp"
#include "CourseUnitPart.hpp"
#include "Criterion.hpp"
#include "InvalidInputException.hpp"
#include "Lesson.hpp"
#include "validation.hpp"

namespace icde::domain {

Planning::Planning(int numberOfWeeks, PlanningData data)
    : numberOfWeeks_(numberOfWeeks), lessons_(std::move(data.lessons)),
      assessments_(std::move(data.assessments)),
      reusedLessons_(std::move(data.reusedLessons)),
      reusedAssessments_(std::move(data.reusedAssessments)) {
    requirePositive("The number of weeks", numberOfWeeks);
}

// Planning makes the lesson, because it holds the lessons and knows the
// duration (Creator, K7).
LessonPtr Planning::addLesson(
    const std::string& name,
    int week,
    const std::string& description,
    const std::vector<CriterionPtr>& criteria
) {
    checkWeek(week);
    auto lesson =
        std::make_shared<Lesson>(PartData{}, name, week, description, criteria);
    // The same check as for a change, so the rule is in one place.
    lesson->changeName(name);
    lessons_.push_back(lesson);
    return lesson;
}

AssessmentPtr Planning::addAssessment(
    const std::string& name,
    AssessmentKind kind,
    int startWeek,
    int deadlineWeek,
    const std::vector<CriterionPtr>& criteria
) {
    checkWeek(startWeek);
    checkWeek(deadlineWeek);
    auto assessment = std::make_shared<Assessment>(
        PartData{},
        name,
        kind,
        startWeek,
        deadlineWeek,
        criteria
    );
    assessment->changeName(name);
    assessments_.push_back(assessment);
    return assessment;
}

void Planning::changeLessonWeek(Lesson& lesson, int week) const {
    checkWeek(week);
    lesson.changeWeek(week);
}

void Planning::changeAssessmentWeeks(
    Assessment& assessment,
    // The same order as in addAssessment.
    // NOLINTNEXTLINE(bugprone-easily-swappable-parameters)
    int startWeek,
    int deadlineWeek
) const {
    checkWeek(startWeek);
    checkWeek(deadlineWeek);
    assessment.changeWeeks(startWeek, deadlineWeek);
}

void Planning::reuse(const LessonPtr& lesson) {
    checkWeek(lesson->week());
    reusedLessons_.push_back(lesson);
}

void Planning::reuse(const AssessmentPtr& assessment) {
    checkWeek(assessment->startWeek());
    checkWeek(assessment->deadlineWeek());
    reusedAssessments_.push_back(assessment);
}

bool Planning::remove(const CourseUnitPart& part) {
    const auto match = [&part](const auto& item) {
        return item->isSameAs(part);
    };
    std::size_t deleted = 0;
    deleted += std::erase_if(lessons_, match);
    deleted += std::erase_if(assessments_, match);
    deleted += std::erase_if(reusedLessons_, match);
    deleted += std::erase_if(reusedAssessments_, match);
    return deleted != 0;
}

bool Planning::contains(const CourseUnitPart& part) const {
    const auto match = [&part](const auto& item) {
        return item->isSameAs(part);
    };
    return std::ranges::any_of(lessons_, match) ||
           std::ranges::any_of(assessments_, match) ||
           std::ranges::any_of(reusedLessons_, match) ||
           std::ranges::any_of(reusedAssessments_, match);
}

CourseUnitPartPtr Planning::findPart(const std::string& partId) const {
    for (const auto& lesson : getLessons()) {
        if (lesson->id() == partId) {
            return lesson;
        }
    }
    for (const auto& assessment : getAssessments()) {
        if (assessment->id() == partId) {
            return assessment;
        }
    }
    return nullptr;
}

LessonPtr Planning::findOwnLesson(const std::string& partId) const {
    const auto found =
        std::ranges::find_if(lessons_, [&partId](const auto& lesson) {
            return lesson->id() == partId;
        });
    return found == lessons_.end() ? nullptr : *found;
}

AssessmentPtr Planning::findOwnAssessment(const std::string& partId) const {
    const auto found =
        std::ranges::find_if(assessments_, [&partId](const auto& assessment) {
            return assessment->id() == partId;
        });
    return found == assessments_.end() ? nullptr : *found;
}

// Own and reused lessons together, so a consistency rule does not see
// the difference (K3).
std::vector<LessonPtr> Planning::getLessons() const {
    auto all = lessons_;
    all.insert(all.end(), reusedLessons_.begin(), reusedLessons_.end());
    return all;
}

std::vector<AssessmentPtr> Planning::getAssessments() const {
    auto all = assessments_;
    all.insert(all.end(), reusedAssessments_.begin(), reusedAssessments_.end());
    return all;
}

void Planning::changeNumberOfWeeks(int numberOfWeeks) {
    requirePositive("The number of weeks", numberOfWeeks);
    // Only the last week of each part matters: the first week is never later.
    int lastWeek = 0;
    for (const auto& lesson : lessons_) {
        lastWeek = std::max(lastWeek, lesson->week());
    }
    for (const auto& assessment : assessments_) {
        lastWeek = std::max(lastWeek, assessment->deadlineWeek());
    }
    if (numberOfWeeks < lastWeek) {
        throw InvalidInputException{
            "The planning runs until week " + std::to_string(lastWeek) +
            ", so the number of weeks cannot be lower."
        };
    }
    numberOfWeeks_ = numberOfWeeks;
}

int Planning::numberOfWeeks() const {
    return numberOfWeeks_;
}

const std::vector<LessonPtr>& Planning::ownLessons() const {
    return lessons_;
}

const std::vector<AssessmentPtr>& Planning::ownAssessments() const {
    return assessments_;
}

const std::vector<LessonPtr>& Planning::reusedLessons() const {
    return reusedLessons_;
}

const std::vector<AssessmentPtr>& Planning::reusedAssessments() const {
    return reusedAssessments_;
}

void Planning::checkWeek(int week) const {
    if (week < 1 || week > numberOfWeeks_) {
        throw InvalidInputException{
            "Week " + std::to_string(week) +
            " is outside the duration of the course unit (week 1 to " +
            std::to_string(numberOfWeeks_) + ")."
        };
    }
}

} // namespace icde::domain
