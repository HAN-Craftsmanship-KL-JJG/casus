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

    // Throws when another template has the name (BR12).
    void addTemplate(
        const std::string& name,
        domain::DocumentKind kind,
        const std::vector<std::string>& parts,
        const std::string& layout
    );

    // The only field is layout.
    // Gives false when another user changed it first (K8).
    [[nodiscard]] bool changeTemplate(
        const std::string& templateName,
        const std::string& field,
        const std::string& oldValue,
        const std::string& newValue
    );

    void removeTemplate(const std::string& templateName);

private:
    // Throws a NotFoundException when the template does not exist.
    [[nodiscard]] domain::DocumentTemplatePtr findTemplate(
        const std::string& templateName
    ) const;

    domain::DocumentTemplateRepository* templates_;
};

} // namespace icde::application

#endif // API_APPLICATION_MANAGEDOCUMENTTEMPLATEHANDLER_HPP
