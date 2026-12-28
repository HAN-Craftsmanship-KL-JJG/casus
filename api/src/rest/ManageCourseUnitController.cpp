// Pattern: Remote Facade, the endpoints of UC01 and UC02.

#include "ManageCourseUnitController.hpp"

#include <json/value.h>

#include <string>

#include "ManageCourseUnitHandler.hpp"
#include "answer.hpp"
#include "courseUnitJson.hpp"

namespace icde::rest {

ManageCourseUnitController::ManageCourseUnitController(
    application::ManageCourseUnitHandler& handler
)
    : handler_(&handler) {}

Json::Value ManageCourseUnitController::listCourseUnits(
    const std::string& programmeName
) const {
    Json::Value courseUnits{Json::arrayValue};
    for (const auto& courseUnit : handler_->listCourseUnits(programmeName)) {
        courseUnits.append(makeCourseUnitSummary(*courseUnit));
    }
    return courseUnits;
}

Json::Value ManageCourseUnitController::getCourseUnit(
    const std::string& code
) const {
    return makeCourseUnit(*handler_->getCourseUnit(code));
}

void ManageCourseUnitController::createCourseUnit(const Json::Value& message) {
    handler_->createCourseUnit(
        readText(message, "programmeName"),
        readKey(message, "code"),
        readText(message, "name"),
        readNumber(message, "credits"),
        readNumber(message, "numberOfWeeks"),
        readKey(message, "outcomeUnitName"),
        readNumber(message, "outcomeUnitCredits")
    );
}

void ManageCourseUnitController::changeCourseUnit(
    const std::string& code,
    const Json::Value& message
) {
    requireChanged(handler_->changeCourseUnit(
        code,
        readText(message, "field"),
        readText(message, "oldValue"),
        readText(message, "newValue")
    ));
}

void ManageCourseUnitController::removeCourseUnit(const std::string& code) {
    handler_->removeCourseUnit(code);
}

void ManageCourseUnitController::addOutcomeUnit(
    const std::string& code,
    const Json::Value& message
) {
    handler_->addOutcomeUnit(
        code,
        readKey(message, "name"),
        readNumber(message, "credits")
    );
}

void ManageCourseUnitController::removeOutcomeUnit(
    const std::string& code,
    const std::string& outcomeUnitName
) {
    handler_->removeOutcomeUnit(code, outcomeUnitName);
}

void ManageCourseUnitController::addLearningOutcome(
    const std::string& code,
    const Json::Value& message
) {
    handler_->addLearningOutcome(
        code,
        readText(message, "outcomeUnitName"),
        readNumber(message, "number"),
        readText(message, "description")
    );
}

void ManageCourseUnitController::changeLearningOutcome(
    const std::string& code,
    const std::string& partId,
    const Json::Value& message
) {
    requireChanged(handler_->changeLearningOutcome(
        code,
        partId,
        readText(message, "field"),
        readText(message, "oldValue"),
        readText(message, "newValue")
    ));
}

void ManageCourseUnitController::removePart(
    const std::string& code,
    const std::string& partId
) {
    handler_->removePart(code, partId);
}

} // namespace icde::rest
