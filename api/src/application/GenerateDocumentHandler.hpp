#ifndef API_APPLICATION_GENERATEDOCUMENTHANDLER_HPP
#define API_APPLICATION_GENERATEDOCUMENTHANDLER_HPP

#include <cstddef>
#include <memory>
#include <string>
#include <vector>

#include "CourseUnitRepository.hpp"
#include "DocumentConverter.hpp"
#include "DocumentTemplateRepository.hpp"
#include "FileType.hpp"

namespace icde::domain {
class DocumentTemplate;
} // namespace icde::domain

namespace icde::application {

class GenerateDocumentHandler {
public:
    explicit GenerateDocumentHandler(domain::CourseUnitRepository& courseUnits,
                                     domain::DocumentTemplateRepository& templates,
                                     domain::DocumentConverter& converter);
    [[nodiscard]] std::vector<std::shared_ptr<domain::DocumentTemplate>> getTemplates() const;
    [[nodiscard]] std::vector<std::byte> generate(const std::string& courseUnitCode,
                                                  const std::string& templateName,
                                                  const std::vector<std::string>& parts,
                                                  domain::FileType fileType);

private:
    domain::CourseUnitRepository* courseUnits_;
    domain::DocumentTemplateRepository* templates_;
    domain::DocumentConverter* converter_;
};

} // namespace icde::application

#endif // API_APPLICATION_GENERATEDOCUMENTHANDLER_HPP
