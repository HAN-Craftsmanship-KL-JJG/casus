#ifndef API_APPLICATION_MANAGEPLANNINGHANDLER_HPP
#define API_APPLICATION_MANAGEPLANNINGHANDLER_HPP

#include <memory>
#include <string>
#include <vector>

#include "AssessmentKind.hpp"
#include "AssessmentLoadRule.hpp"
#include "ConsistencyRule.hpp"
#include "CourseUnitRepository.hpp"
#include "LessonContributesRule.hpp"
#include "Violation.hpp"

namespace icde::domain {
class Criterion;
} // namespace icde::domain

namespace icde::application {

class ManagePlanningHandler {
public:
    explicit ManagePlanningHandler(
        domain::CourseUnitRepository& courseUnits,
        domain::LessonContributesRule& lessonRule,
        domain::AssessmentLoadRule& assessmentLoadRule
    );

    [[nodiscard]] std::vector<std::shared_ptr<domain::Criterion>> getCriteria(
        const std::string& courseUnitCode
    ) const;

    [[nodiscard]] std::vector<domain::Violation> addLesson(
        const std::string& courseUnitCode,
        const std::string& name,
        int week,
        const std::string& description,
        const std::vector<std::string>& criterionCodes
    );

    [[nodiscard]] std::vector<domain::Violation> addAssessment(
        const std::string& courseUnitCode,
        const std::string& name,
        domain::AssessmentKind kind,
        int startWeek,
        int deadlineWeek,
        const std::vector<std::string>& criterionCodes
    );

private:
    domain::CourseUnitRepository* courseUnits_;
    domain::ConsistencyRule* lessonRule_;
    domain::ConsistencyRule* assessmentLoadRule_;
};

} // namespace icde::application

#endif // API_APPLICATION_MANAGEPLANNINGHANDLER_HPP
