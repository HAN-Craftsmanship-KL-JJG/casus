// Pattern: Remote Facade, the endpoints of UC10.

#ifndef API_REST_MANAGEDOCUMENTTEMPLATECONTROLLER_HPP
#define API_REST_MANAGEDOCUMENTTEMPLATECONTROLLER_HPP

#include <json/value.h>

#include <string>

#include "ManageDocumentTemplateHandler.hpp"

namespace icde::rest {

// Translates the REST calls of UC10 to calls of ManageDocumentTemplateHandler.
// It has no business rules (Remote Facade).
// GenerateDocumentController gives the list of templates, because UC06 needs
// the same list.
class ManageDocumentTemplateController {
public:
    explicit ManageDocumentTemplateController(
        application::ManageDocumentTemplateHandler& handler
    );

    void addTemplate(const Json::Value& message);

    // Throws a ConflictException when another user changed the field first
    // (K8).
    void changeTemplate(
        const std::string& templateName,
        const Json::Value& message
    );

    void removeTemplate(const std::string& templateName);

private:
    application::ManageDocumentTemplateHandler* handler_;
};

} // namespace icde::rest

#endif // API_REST_MANAGEDOCUMENTTEMPLATECONTROLLER_HPP
