#include "BeheerOWEController.hpp"

#include <json/value.h>

#include <map>
#include <string>

#include "BeheerOWEHandler.hpp"
#include "OngeldigeInvoerException.hpp"
#include "answer.hpp"
#include "courseUnitJson.hpp"

namespace icde::rest {

namespace {

// The code of an OWE and the naam of an EVL are a part of the path of the API.
// A slash splits the path, so the API could never find the object again.
// This is a rule of HTTP and not of education, so it is here and not in the domein.
std::string readKey(const Json::Value& message, const char* field) {
    auto key = readText(message, field);
    if (key.find('/') != std::string::npos) {
        throw domein::OngeldigeInvoerException{"A code or the name of an EVL cannot contain a /."};
    }
    return key;
}

// The name of a field in the contract, and its name in the class diagram.
// A field that is not here cannot change.
std::string toAttribute(const std::string& field) {
    static const std::map<std::string, std::string> attributes{
        {"name", "naam"},
        {"credits", "studiepunten"},
        {"numberOfWeeks", "aantalWeken"},
    };
    const auto attribute = attributes.find(field);
    if (attribute == attributes.end()) {
        throw domein::OngeldigeInvoerException{"The field " + field + " cannot be changed."};
    }
    return attribute->second;
}

} // namespace

BeheerOWEController::BeheerOWEController(applicatie::BeheerOWEHandler& handler)
    : handler_(&handler) {}

Json::Value BeheerOWEController::listOWEs(const std::string& opleidingNaam) const {
    Json::Value courseUnits{Json::arrayValue};
    for (const auto& owe : handler_->listOWEs(opleidingNaam)) {
        courseUnits.append(makeCourseUnitSummary(*owe));
    }
    return courseUnits;
}

Json::Value BeheerOWEController::getOWE(const std::string& code) const {
    return makeCourseUnit(*handler_->getOWE(code));
}

void BeheerOWEController::maakOWE(const Json::Value& message) {
    handler_->maakOWE(readText(message, "programmeName"), readKey(message, "code"),
                      readText(message, "name"), readNumber(message, "credits"),
                      readNumber(message, "numberOfWeeks"), readKey(message, "outcomeUnitName"),
                      readNumber(message, "outcomeUnitCredits"));
}

void BeheerOWEController::changeOWE(const std::string& code, const Json::Value& message) {
    if (!handler_->changeOWE(code, toAttribute(readText(message, "field")),
                             readText(message, "oldValue"), readText(message, "newValue"))) {
        throw ConflictException{"Someone else has changed this field in the meantime."};
    }
}

void BeheerOWEController::verwijderOWE(const std::string& code) {
    handler_->verwijderOWE(code);
}

void BeheerOWEController::toevoegenEVL(const std::string& code, const Json::Value& message) {
    handler_->toevoegenEVL(code, readKey(message, "name"), readNumber(message, "credits"));
}

void BeheerOWEController::verwijderEVL(const std::string& code, const std::string& evlNaam) {
    handler_->verwijderEVL(code, evlNaam);
}

} // namespace icde::rest
