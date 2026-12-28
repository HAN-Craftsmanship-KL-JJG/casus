// Pattern: Remote Facade, the endpoints of UC10.

#include "ManageDocumentTemplateController.hpp"

#include <json/value.h>

#include <string>

#include "ManageDocumentTemplateHandler.hpp"
#include "answer.hpp"
#include "documentKindJson.hpp"

namespace icde::rest {

ManageDocumentTemplateController::ManageDocumentTemplateController(
    application::ManageDocumentTemplateHandler& handler
)
    : handler_(&handler) {}

void ManageDocumentTemplateController::addTemplate(const Json::Value& message) {
    handler_->addTemplate(
        // The name is a part of the path of changeTemplate.
        readKey(message, "name"),
        readDocumentKind(message),
        readTexts(message, "parts"),
        readText(message, "layout")
    );
}

void ManageDocumentTemplateController::changeTemplate(
    const std::string& templateName,
    const Json::Value& message
) {
    requireChanged(handler_->changeTemplate(
        templateName,
        readText(message, "field"),
        readText(message, "oldValue"),
        readText(message, "newValue")
    ));
}

void ManageDocumentTemplateController::removeTemplate(
    const std::string& templateName
) {
    handler_->removeTemplate(templateName);
}

} // namespace icde::rest
