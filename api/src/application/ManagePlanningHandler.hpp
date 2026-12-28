// Pattern: Service Layer and GRASP Controller, for UC04 and UC11 (K1).

#ifndef API_APPLICATION_MANAGEPLANNINGHANDLER_HPP
#define API_APPLICATION_MANAGEPLANNINGHANDLER_HPP

#include <optional>
#include <string>
#include <vector>

#include "AssessmentKind.hpp"
#include "AssessmentLoadRule.hpp"
#include "ConsistencyRule.hpp"
#include "CourseUnitRepository.hpp"
#include "Criterion.hpp"
#include "LessonContributesRule.hpp"
#include "Violation.hpp"

namespace icde::application {

class ManagePlanningHandler {
public:
    explicit ManagePlanningHandler(
        domain::CourseUnitRepository& courseUnits,
        const domain::LessonContributesRule& lessonRule,
        const domain::AssessmentLoadRule& assessmentLoadRule
    );

    [[nodiscard]] std::vector<domain::CriterionPtr> getCriteria(
        const std::string& courseUnitCode
    ) const;

    // Gives the violations of the new lesson. The lesson is also stored when
    // there are some (flow 6A).
    [[nodiscard]] std::vector<domain::Violation> addLesson(
        const std::string& courseUnitCode,
        const std::string& name,
        int week,
        const std::string& description,
        const std::vector<std::string>& criterionCodes
    );

    // Changes the name, week or description, and gives the same as addLesson.
    // Gives nothing when another user changed the field first (K8).
    [[nodiscard]] std::optional<std::vector<domain::Violation>> changeLesson(
        const std::string& courseUnitCode,
        const std::string& partId,
        const std::string& field,
        const std::string& oldValue,
        const std::string& newValue
    );

    // Gives the weeks with too many assessments in which the new one runs.
    // It is also stored when there are some (flow 6A).
    [[nodiscard]] std::vector<domain::Violation> addAssessment(
        const std::string& courseUnitCode,
        const std::string& name,
        domain::AssessmentKind kind,
        int startWeek,
        int deadlineWeek,
        const std::vector<std::string>& criterionCodes
    );

    // Changes the name, startWeek or deadlineWeek, with the same result
    // as changeLesson.
    [[nodiscard]] std::optional<std::vector<domain::Violation>>
    changeAssessment(
        const std::string& courseUnitCode,
        const std::string& partId,
        const std::string& field,
        const std::string& oldValue,
        const std::string& newValue
    );

    // Links one criterion to an own lesson, or removes that link (K12).
    // Gives the same as addLesson.
    [[nodiscard]] std::vector<domain::Violation> addLessonCriterion(
        const std::string& courseUnitCode,
        const std::string& partId,
        const std::string& criterionCode
    );
    [[nodiscard]] std::vector<domain::Violation> removeLessonCriterion(
        const std::string& courseUnitCode,
        const std::string& partId,
        const std::string& criterionCode
    );

    // The same for an own assessment.
    [[nodiscard]] std::vector<domain::Violation> addAssessmentCriterion(
        const std::string& courseUnitCode,
        const std::string& partId,
        const std::string& criterionCode
    );
    [[nodiscard]] std::vector<domain::Violation> removeAssessmentCriterion(
        const std::string& courseUnitCode,
        const std::string& partId,
        const std::string& criterionCode
    );

private:
    domain::CourseUnitRepository* courseUnits_;
    const domain::ConsistencyRule* lessonRule_;
    const domain::ConsistencyRule* assessmentLoadRule_;
};

} // namespace icde::application

#endif // API_APPLICATION_MANAGEPLANNINGHANDLER_HPP
