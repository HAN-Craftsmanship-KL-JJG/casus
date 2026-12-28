#include "ManageDocumentTemplateHandler.hpp"

#include <string>
#include <vector>

#include "DocumentKind.hpp"
#include "DocumentTemplateRepository.hpp"

namespace icde::application {

ManageDocumentTemplateHandler::ManageDocumentTemplateHandler(
    domain::DocumentTemplateRepository& templates)
    : templates_(&templates) {}

void ManageDocumentTemplateHandler::addTemplate(const std::string& /*name*/,
                                                domain::DocumentKind /*kind*/,
                                                const std::vector<std::string>& /*parts*/,
                                                const std::string& /*layout*/) {}

} // namespace icde::application
