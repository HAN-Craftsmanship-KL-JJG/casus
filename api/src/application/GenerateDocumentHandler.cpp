#include "GenerateDocumentHandler.hpp"

#include <cstddef>
#include <memory>
#include <string>
#include <vector>

#include "CourseUnitRepository.hpp"
#include "DocumentConverter.hpp"
#include "DocumentTemplate.hpp"
#include "DocumentTemplateRepository.hpp"
#include "FileType.hpp"

namespace icde::application {

GenerateDocumentHandler::GenerateDocumentHandler(domain::CourseUnitRepository& courseUnits,
                                                 domain::DocumentTemplateRepository& templates,
                                                 domain::DocumentConverter& converter)
    : courseUnits_(&courseUnits), templates_(&templates), converter_(&converter) {}

std::vector<std::shared_ptr<domain::DocumentTemplate>>
GenerateDocumentHandler::getTemplates() const {
    return templates_->findAll();
}

std::vector<std::byte> GenerateDocumentHandler::generate(const std::string& courseUnitCode,
                                                         const std::string& /*templateName*/,
                                                         const std::vector<std::string>& /*parts*/,
                                                         domain::FileType /*fileType*/) {
    [[maybe_unused]] const auto found = courseUnits_->find(courseUnitCode);
    return {};
}

} // namespace icde::application
