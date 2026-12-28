// Pattern: Service Layer and GRASP Controller, for UC10 (K1).

#include "ManageDocumentTemplateHandler.hpp"

#include <string>
#include <vector>

#include "DocumentKind.hpp"
#include "DocumentTemplate.hpp"
#include "DocumentTemplateRepository.hpp"
#include "InvalidInputException.hpp"
#include "NotFoundException.hpp"
#include "fieldChange.hpp"

namespace icde::application {

ManageDocumentTemplateHandler::ManageDocumentTemplateHandler(
    domain::DocumentTemplateRepository& templates
)
    : templates_(&templates) {}

// The handler checks the name, because a template knows only itself (BR12).
void ManageDocumentTemplateHandler::addTemplate(
    const std::string& name,
    domain::DocumentKind kind,
    const std::vector<std::string>& parts,
    const std::string& layout
) {
    const domain::DocumentTemplate documentTemplate{{
        .name = name,
        .documentKind = kind,
        .parts = parts,
        .layout = layout,
    }};
    if (templates_->find(name)) {
        throw domain::InvalidInputException{
            "There already is a template with the name " + name + "."
        };
    }
    templates_->save(documentTemplate);
}

// ICDE stores no documents, so nothing refers to the template (A9).
void ManageDocumentTemplateHandler::removeTemplate(
    const std::string& templateName
) {
    templates_->remove(*findTemplate(templateName));
}

bool ManageDocumentTemplateHandler::changeTemplate(
    // NOLINTNEXTLINE(bugprone-easily-swappable-parameters)
    const std::string& templateName,
    const std::string& field,
    const std::string& oldValue,
    const std::string& newValue
) {
    const auto documentTemplate = findTemplate(templateName);
    if (field != "layout") {
        throw unknownField(field);
    }
    documentTemplate->changeLayout(newValue);
    return templates_->changeLayout(templateName, oldValue, newValue);
}

domain::DocumentTemplatePtr ManageDocumentTemplateHandler::findTemplate(
    const std::string& templateName
) const {
    auto documentTemplate = templates_->find(templateName);
    if (!documentTemplate) {
        throw domain::NotFoundException{
            "The template " + templateName + " does not exist."
        };
    }
    return documentTemplate;
}

} // namespace icde::application
