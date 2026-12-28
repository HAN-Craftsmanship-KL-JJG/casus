// Pattern: Remote Facade, the endpoints of UC01 and UC02.

#include "ManageCourseUnitController.hpp"

#include <json/value.h>

#include <string>

#include "InvalidInputException.hpp"
#include "ManageCourseUnitHandler.hpp"
#include "answer.hpp"
#include "courseUnitJson.hpp"

namespace icde::rest {

namespace {

// The code of a course unit and the name of an outcome unit are a part of
// the path of the API.
// A slash splits the path, so the API could never find the object again.
// This is a rule of HTTP and not of education, so it is here
// and not in the domain.
std::string readKey(const Json::Value& message, const char* field) {
    auto key = readText(message, field);
    if (key.find('/') != std::string::npos) {
        throw domain::InvalidInputException{
            "A code or the name of an outcome unit cannot contain a /."
        };
    }
    return key;
}

// The handler gives false when another user changed the field first (K8).
void requireChanged(bool changed) {
    if (!changed) {
        throw ConflictException{
            "Someone else has changed this field in the meantime."
        };
    }
}

} // namespace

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
