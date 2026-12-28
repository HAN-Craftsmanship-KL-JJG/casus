// Pattern: Remote Facade, the endpoints of UC04.

#include "ManagePlanningController.hpp"

#include <json/value.h>

#include <optional>
#include <string>
#include <vector>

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

} // namespace icde::rest
