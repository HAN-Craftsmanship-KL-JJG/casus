// Pattern: Remote Facade, the endpoints of UC06.

#ifndef API_REST_GENERATEDOCUMENTCONTROLLER_HPP
#define API_REST_GENERATEDOCUMENTCONTROLLER_HPP

#include <json/value.h>

#include <string>

#include "FileType.hpp"
#include "GenerateDocumentHandler.hpp"

namespace icde::rest {

// Translates the REST calls of UC06 to calls of
// GenerateDocumentHandler (Remote Facade).
class GenerateDocumentController {
public:
    explicit GenerateDocumentController(
        application::GenerateDocumentHandler& handler
    );

    [[nodiscard]] Json::Value getTemplates() const;

    // The bytes of the file, in a string because Drogon sends a string.
    [[nodiscard]] std::string generate(
        const std::string& code,
        const Json::Value& message,
        domain::FileType fileType
    );

private:
    application::GenerateDocumentHandler* handler_;
};

// The header Accept chooses the kind of file, so another
// kind needs no new path.
// Word when the header asks for it, and PDF in every other case.
[[nodiscard]] domain::FileType chooseFileType(const std::string& accept);
[[nodiscard]] std::string contentType(domain::FileType fileType);

} // namespace icde::rest

#endif // API_REST_GENERATEDOCUMENTCONTROLLER_HPP
