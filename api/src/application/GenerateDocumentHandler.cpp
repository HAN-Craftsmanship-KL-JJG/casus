// Pattern: Service Layer and GRASP Controller, for UC06 (K1).

#include "GenerateDocumentHandler.hpp"

#include <cstddef>
#include <string>
#include <vector>

#include "CourseUnitRepository.hpp"
#include "DocumentConverter.hpp"
#include "DocumentTemplate.hpp"
#include "DocumentTemplateRepository.hpp"
#include "FileType.hpp"
#include "InvalidInputException.hpp"
#include "NotFoundException.hpp"
#include "findCourseUnit.hpp"
#include "joinTexts.hpp"

namespace icde::application {

GenerateDocumentHandler::GenerateDocumentHandler(
    domain::CourseUnitRepository& courseUnits,
    domain::DocumentTemplateRepository& templates,
    domain::DocumentConverter& converter
)
    : courseUnits_(&courseUnits), templates_(&templates),
      converter_(&converter) {}

std::vector<domain::DocumentTemplatePtr>
GenerateDocumentHandler::getTemplates() const {
    return templates_->findAll();
}

// The class diagram gives these parameters.
std::vector<std::byte> GenerateDocumentHandler::generate(
    // NOLINTNEXTLINE(bugprone-easily-swappable-parameters)
    const std::string& courseUnitCode,
    const std::string& templateName,
    const std::vector<std::string>& parts,
    domain::FileType fileType
) {
    const auto courseUnit = findCourseUnit(*courseUnits_, courseUnitCode);
    const auto documentTemplate = templates_->find(templateName);
    if (!documentTemplate) {
        throw domain::NotFoundException{
            "The template " + templateName + " does not exist."
        };
    }
    // Check this first, because the documentserver is slow and cannot
    // tell what is missing.
    const auto missing = documentTemplate->findMissingData(*courseUnit, parts);
    if (!missing.empty()) {
        throw domain::InvalidInputException{
            "The course unit has no data for: " +
            domain::joinTexts(missing, ", ") + "."
        };
    }
    return converter_->convert(
        documentTemplate->createContent(*courseUnit, parts),
        documentTemplate->layout(),
        fileType
    );
}

} // namespace icde::application
