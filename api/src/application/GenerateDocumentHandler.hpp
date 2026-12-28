// Pattern: Service Layer and GRASP Controller, for UC06 (K1).

#ifndef API_APPLICATION_GENERATEDOCUMENTHANDLER_HPP
#define API_APPLICATION_GENERATEDOCUMENTHANDLER_HPP

#include <cstddef>
#include <string>
#include <vector>

#include "CourseUnitRepository.hpp"
#include "DocumentConverter.hpp"
#include "DocumentTemplate.hpp"
#include "DocumentTemplateRepository.hpp"
#include "FileType.hpp"

namespace icde::application {

// Runs UC06. The document template makes the content, and the converter
// makes the file (K5).
// The handler only connects the two, so each can change without the
// other (Low Coupling).
class GenerateDocumentHandler {
public:
    explicit GenerateDocumentHandler(
        domain::CourseUnitRepository& courseUnits,
        domain::DocumentTemplateRepository& templates,
        domain::DocumentConverter& converter
    );

    [[nodiscard]] std::vector<domain::DocumentTemplatePtr> getTemplates() const;

    [[nodiscard]] std::vector<std::byte> generate(
        const std::string& courseUnitCode,
        const std::string& templateName,
        const std::vector<std::string>& parts,
        domain::FileType fileType
    );

private:
    domain::CourseUnitRepository* courseUnits_;
    domain::DocumentTemplateRepository* templates_;
    domain::DocumentConverter* converter_;
};

} // namespace icde::application

#endif // API_APPLICATION_GENERATEDOCUMENTHANDLER_HPP
