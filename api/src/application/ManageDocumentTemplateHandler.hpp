// Pattern: Service Layer and GRASP Controller, for UC10 (K1).

#ifndef API_APPLICATION_MANAGEDOCUMENTTEMPLATEHANDLER_HPP
#define API_APPLICATION_MANAGEDOCUMENTTEMPLATEHANDLER_HPP

#include <string>
#include <vector>

#include "DocumentKind.hpp"
#include "DocumentTemplateRepository.hpp"

namespace icde::application {

class ManageDocumentTemplateHandler {
public:
    explicit ManageDocumentTemplateHandler(
        domain::DocumentTemplateRepository& templates
    );

    void addTemplate(
        const std::string& name,
        domain::DocumentKind kind,
        const std::vector<std::string>& parts,
        const std::string& layout
    );

private:
    domain::DocumentTemplateRepository* templates_;
};

} // namespace icde::application

#endif // API_APPLICATION_MANAGEDOCUMENTTEMPLATEHANDLER_HPP
