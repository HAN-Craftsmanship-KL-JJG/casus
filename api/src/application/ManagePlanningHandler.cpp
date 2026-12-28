// Pattern: Service Layer and GRASP Controller, for UC04 and UC11 (K1).

#include "ManagePlanningHandler.hpp"

#include <optional>
#include <string>
#include <vector>

#include "Assessment.hpp"
#include "AssessmentKind.hpp"
#include "AssessmentLoadRule.hpp"
#include "ConsistencyRule.hpp"
#include "CourseUnit.hpp"
#include "CourseUnitPart.hpp"
#include "CourseUnitRepository.hpp"
#include "Criterion.hpp"
#include "Lesson.hpp"
#include "LessonContributesRule.hpp"
#include "NotFoundException.hpp"
#include "Planning.hpp"
#include "Rubric.hpp"
#include "Violation.hpp"
#include "fieldChange.hpp"
#include "findCourseUnit.hpp"

namespace icde::application {

namespace {

// Checks the rule, and keeps only the violations of the saved part (S2).
std::vector<domain::Violation> findViolations(
    const domain::ConsistencyRule& rule,
    const domain::CourseUnit& courseUnit,
    const domain::CourseUnitPart& part
) {
    auto violations = rule.check(courseUnit);
    std::erase_if(violations, [&part](const auto& violation) {
        return !violation.concerns(part);
    });
    return violations;
}

// Only the course unit of origin may change a part (BR7).
domain::LessonPtr findOwnLesson(
    const domain::Planning& planning,
    const std::string& partId
) {
    auto lesson = planning.findOwnLesson(partId);
    if (!lesson) {
        throw domain::NotFoundException{
            "This course unit has no lesson of its own with this id."
        };
    }
    return lesson;
}

domain::AssessmentPtr findOwnAssessment(
    const domain::Planning& planning,
    const std::string& partId
) {
    auto assessment = planning.findOwnAssessment(partId);
    if (!assessment) {
        throw domain::NotFoundException{
            "This course unit has no assessment of its own with this id."
        };
    }
    return assessment;
}

} // namespace

ManagePlanningHandler::ManagePlanningHandler(
    domain::CourseUnitRepository& courseUnits,
    const domain::LessonContributesRule& lessonRule,
    const domain::AssessmentLoadRule& assessmentLoadRule
)
    : courseUnits_(&courseUnits), lessonRule_(&lessonRule),
      assessmentLoadRule_(&assessmentLoadRule) {}

std::vector<domain::CriterionPtr> ManagePlanningHandler::getCriteria(
    const std::string& courseUnitCode
) const {
    return findCourseUnit(*courseUnits_, courseUnitCode)
        ->rubric()
        .getCriteria();
}

// The class diagram gives these parameters, and rest fills them
// by name from the JSON.
std::vector<domain::Violation> ManagePlanningHandler::addLesson(
    // NOLINTNEXTLINE(bugprone-easily-swappable-parameters)
    const std::string& courseUnitCode,
    const std::string& name,
    int week,
    const std::string& description,
    const std::vector<std::string>& criterionCodes
) {
    const auto courseUnit = findCourseUnit(*courseUnits_, courseUnitCode);
    const auto lesson = courseUnit->planning().addLesson(
        name,
        week,
        description,
        courseUnit->rubric().findCriteria(criterionCodes)
    );
    // Saves first, because a violation is a warning and no error (flow 6A).
    courseUnits_->save(*courseUnit);
    return findViolations(*lessonRule_, *courseUnit, *lesson);
}

// First the domain checks the new value with the same rules as
// for a new lesson.
// Then the repository changes only this field, so the changes
// of others stay (K8).
std::optional<std::vector<domain::Violation>>
ManagePlanningHandler::changeLesson(
    // NOLINTNEXTLINE(bugprone-easily-swappable-parameters)
    const std::string& courseUnitCode,
    const std::string& partId,
    const std::string& field,
    const std::string& oldValue,
    const std::string& newValue
) {
    const auto courseUnit = findCourseUnit(*courseUnits_, courseUnitCode);
    const auto lesson = findOwnLesson(courseUnit->planning(), partId);
    if (field == "name") {
        lesson->changeName(newValue);
    } else if (field == "week") {
        courseUnit->planning().changeLessonWeek(*lesson, toNumber(newValue));
    } else if (field == "description") {
        lesson->changeDescription(newValue);
    } else {
        throw unknownField(field);
    }
    if (!courseUnits_->changeField(
            lesson->id(),
            "Lesson." + field,
            oldValue,
            newValue
        )) {
        return std::nullopt;
    }
    return findViolations(*lessonRule_, *courseUnit, *lesson);
}

// The class diagram gives these parameters.
std::vector<domain::Violation> ManagePlanningHandler::addAssessment(
    // NOLINTNEXTLINE(bugprone-easily-swappable-parameters)
    const std::string& courseUnitCode,
    const std::string& name,
    domain::AssessmentKind kind,
    // NOLINTNEXTLINE(bugprone-easily-swappable-parameters)
    int startWeek,
    int deadlineWeek,
    const std::vector<std::string>& criterionCodes
) {
    const auto courseUnit = findCourseUnit(*courseUnits_, courseUnitCode);
    const auto assessment = courseUnit->planning().addAssessment(
        name,
        kind,
        startWeek,
        deadlineWeek,
        courseUnit->rubric().findCriteria(criterionCodes)
    );
    // Saves first, as addLesson does.
    courseUnits_->save(*courseUnit);
    return findViolations(*assessmentLoadRule_, *courseUnit, *assessment);
}

// The same steps as changeLesson.
std::optional<std::vector<domain::Violation>>
ManagePlanningHandler::changeAssessment(
    // NOLINTNEXTLINE(bugprone-easily-swappable-parameters)
    const std::string& courseUnitCode,
    const std::string& partId,
    const std::string& field,
    const std::string& oldValue,
    const std::string& newValue
) {
    const auto courseUnit = findCourseUnit(*courseUnits_, courseUnitCode);
    const domain::Planning& planning = courseUnit->planning();
    const auto assessment = findOwnAssessment(planning, partId);
    if (field == "name") {
        assessment->changeName(newValue);
    } else if (field == "startWeek") {
        planning.changeAssessmentWeeks(
            *assessment,
            toNumber(newValue),
            assessment->deadlineWeek()
        );
    } else if (field == "deadlineWeek") {
        planning.changeAssessmentWeeks(
            *assessment,
            assessment->startWeek(),
            toNumber(newValue)
        );
    } else {
        throw unknownField(field);
    }
    if (!courseUnits_->changeField(
            assessment->id(),
            "Assessment." + field,
            oldValue,
            newValue
        )) {
        return std::nullopt;
    }
    return findViolations(*assessmentLoadRule_, *courseUnit, *assessment);
}

// findCriteria searches the own and the reused criteria of the course unit, and
// throws for any other code (BR11, BR14).
std::vector<domain::Violation> ManagePlanningHandler::addLessonCriterion(
    // NOLINTNEXTLINE(bugprone-easily-swappable-parameters)
    const std::string& courseUnitCode,
    const std::string& partId,
    const std::string& criterionCode
) {
    const auto courseUnit = findCourseUnit(*courseUnits_, courseUnitCode);
    const auto lesson = findOwnLesson(courseUnit->planning(), partId);
    const auto criterion =
        courseUnit->rubric().findCriteria({criterionCode}).front();
    lesson->addCriterion(criterion);
    courseUnits_->linkCriterion(*lesson, *criterion);
    return findViolations(*lessonRule_, *courseUnit, *lesson);
}

std::vector<domain::Violation> ManagePlanningHandler::removeLessonCriterion(
    // NOLINTNEXTLINE(bugprone-easily-swappable-parameters)
    const std::string& courseUnitCode,
    const std::string& partId,
    const std::string& criterionCode
) {
    const auto courseUnit = findCourseUnit(*courseUnits_, courseUnitCode);
    const auto lesson = findOwnLesson(courseUnit->planning(), partId);
    const auto criterion =
        courseUnit->rubric().findCriteria({criterionCode}).front();
    lesson->removeCriterion(*criterion);
    courseUnits_->unlinkCriterion(*lesson, *criterion);
    return findViolations(*lessonRule_, *courseUnit, *lesson);
}

std::vector<domain::Violation> ManagePlanningHandler::addAssessmentCriterion(
    // NOLINTNEXTLINE(bugprone-easily-swappable-parameters)
    const std::string& courseUnitCode,
    const std::string& partId,
    const std::string& criterionCode
) {
    const auto courseUnit = findCourseUnit(*courseUnits_, courseUnitCode);
    const auto assessment = findOwnAssessment(courseUnit->planning(), partId);
    const auto criterion =
        courseUnit->rubric().findCriteria({criterionCode}).front();
    assessment->addCriterion(criterion);
    courseUnits_->linkCriterion(*assessment, *criterion);
    return findViolations(*assessmentLoadRule_, *courseUnit, *assessment);
}

std::vector<domain::Violation> ManagePlanningHandler::removeAssessmentCriterion(
    // NOLINTNEXTLINE(bugprone-easily-swappable-parameters)
    const std::string& courseUnitCode,
    const std::string& partId,
    const std::string& criterionCode
) {
    const auto courseUnit = findCourseUnit(*courseUnits_, courseUnitCode);
    const auto assessment = findOwnAssessment(courseUnit->planning(), partId);
    const auto criterion =
        courseUnit->rubric().findCriteria({criterionCode}).front();
    assessment->removeCriterion(*criterion);
    courseUnits_->unlinkCriterion(*assessment, *criterion);
    return findViolations(*assessmentLoadRule_, *courseUnit, *assessment);
}

} // namespace icde::application
