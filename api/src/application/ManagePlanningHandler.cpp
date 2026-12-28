#include "ManagePlanningHandler.hpp"

#include <memory>
#include <string>
#include <vector>

#include "AssessmentKind.hpp"
#include "AssessmentLoadRule.hpp"
#include "CourseUnitRepository.hpp"
#include "Criterion.hpp"
#include "LessonContributesRule.hpp"
#include "Violation.hpp"

namespace icde::application {

ManagePlanningHandler::ManagePlanningHandler(domain::CourseUnitRepository& courseUnits,
                                             domain::LessonContributesRule& lessonRule,
                                             domain::AssessmentLoadRule& assessmentLoadRule)
    : courseUnits_(&courseUnits), lessonRule_(&lessonRule),
      assessmentLoadRule_(&assessmentLoadRule) {}

std::vector<std::shared_ptr<domain::Criterion>>
ManagePlanningHandler::getCriteria(const std::string& courseUnitCode) const {
    [[maybe_unused]] const auto found = courseUnits_->find(courseUnitCode);
    return {};
}

std::vector<domain::Violation>
ManagePlanningHandler::addLesson(const std::string& courseUnitCode, const std::string& /*name*/,
                                 int /*week*/, const std::string& /*description*/,
                                 const std::vector<std::string>& /*criterionCodes*/) {
    [[maybe_unused]] const auto found = courseUnits_->find(courseUnitCode);
    return {};
}

std::vector<domain::Violation> ManagePlanningHandler::addAssessment(
    const std::string& courseUnitCode, const std::string& /*name*/, domain::AssessmentKind /*kind*/,
    int /*startWeek*/, int /*deadlineWeek*/, const std::vector<std::string>& /*criterionCodes*/) {
    [[maybe_unused]] const auto found = courseUnits_->find(courseUnitCode);
    return {};
}

} // namespace icde::application
