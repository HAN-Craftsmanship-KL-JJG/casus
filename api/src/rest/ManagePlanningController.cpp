// Pattern: Remote Facade, the endpoints of UC04 and UC11.

#include "ManagePlanningController.hpp"

#include <json/value.h>

#include <optional>
#include <string>
#include <vector>

#include "AssessmentKind.hpp"
#include "ManagePlanningHandler.hpp"
#include "Violation.hpp"
#include "answer.hpp"
#include "courseUnitJson.hpp"
#include "violationJson.hpp"

namespace icde::rest {

namespace {

// The handler gives nothing when another user changed the field first (K8).
Json::Value makeChanged(
    const std::optional<std::vector<domain::Violation>>& violations
) {
    if (!violations) {
        throw changedByAnotherUser();
    }
    return makeViolations(*violations);
}

// The contract has only these two values, so another one is a bad message.
domain::AssessmentKind readKind(const Json::Value& message) {
    const auto kind = readText(message, "kind");
    if (kind == "TEST") {
        return domain::AssessmentKind::TEST;
    }
    if (kind == "ASSIGNMENT") {
        return domain::AssessmentKind::ASSIGNMENT;
    }
    throw BadMessageException{"The field kind is not TEST or ASSIGNMENT."};
}

} // namespace

ManagePlanningController::ManagePlanningController(
    application::ManagePlanningHandler& handler
)
    : handler_(&handler) {}

Json::Value ManagePlanningController::getCriteria(
    const std::string& courseUnitCode
) const {
    return makeCriteria(handler_->getCriteria(courseUnitCode));
}

Json::Value ManagePlanningController::addLesson(
    const std::string& courseUnitCode,
    const Json::Value& message
) {
    return makeViolations(handler_->addLesson(
        courseUnitCode,
        readText(message, "name"),
        readNumber(message, "week"),
        readText(message, "description"),
        readTexts(message, "criterionCodes")
    ));
}

Json::Value ManagePlanningController::changeLesson(
    const std::string& courseUnitCode,
    const std::string& partId,
    const Json::Value& message
) {
    return makeChanged(handler_->changeLesson(
        courseUnitCode,
        partId,
        readText(message, "field"),
        readText(message, "oldValue"),
        readText(message, "newValue")
    ));
}

Json::Value ManagePlanningController::addAssessment(
    const std::string& courseUnitCode,
    const Json::Value& message
) {
    return makeViolations(handler_->addAssessment(
        courseUnitCode,
        readText(message, "name"),
        readKind(message),
        readNumber(message, "startWeek"),
        readNumber(message, "deadlineWeek"),
        readTexts(message, "criterionCodes")
    ));
}

Json::Value ManagePlanningController::changeAssessment(
    const std::string& courseUnitCode,
    const std::string& partId,
    const Json::Value& message
) {
    return makeChanged(handler_->changeAssessment(
        courseUnitCode,
        partId,
        readText(message, "field"),
        readText(message, "oldValue"),
        readText(message, "newValue")
    ));
}

Json::Value ManagePlanningController::addLessonCriterion(
    const std::string& courseUnitCode,
    const std::string& partId,
    const std::string& criterionCode
) {
    return makeViolations(
        handler_->addLessonCriterion(courseUnitCode, partId, criterionCode)
    );
}

Json::Value ManagePlanningController::removeLessonCriterion(
    const std::string& courseUnitCode,
    const std::string& partId,
    const std::string& criterionCode
) {
    return makeViolations(
        handler_->removeLessonCriterion(courseUnitCode, partId, criterionCode)
    );
}

Json::Value ManagePlanningController::addAssessmentCriterion(
    const std::string& courseUnitCode,
    const std::string& partId,
    const std::string& criterionCode
) {
    return makeViolations(
        handler_->addAssessmentCriterion(courseUnitCode, partId, criterionCode)
    );
}

Json::Value ManagePlanningController::removeAssessmentCriterion(
    const std::string& courseUnitCode,
    const std::string& partId,
    const std::string& criterionCode
) {
    return makeViolations(handler_->removeAssessmentCriterion(
        courseUnitCode,
        partId,
        criterionCode
    ));
}

} // namespace icde::rest
