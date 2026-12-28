#ifndef API_REST_GENEREERDOCUMENTCONTROLLER_HPP
#define API_REST_GENEREERDOCUMENTCONTROLLER_HPP

#include <json/value.h>

#include <string>

#include "Bestandstype.hpp"
#include "GenereerDocumentHandler.hpp"

namespace icde::rest {

// Translates the REST calls of UC06 to calls of GenereerDocumentHandler (Remote Facade).
class GenereerDocumentController {
public:
    explicit GenereerDocumentController(applicatie::GenereerDocumentHandler& handler);

    [[nodiscard]] Json::Value geefSjablonen() const;
    // The bytes of the file, in a string because Drogon sends a string.
    [[nodiscard]] std::string genereer(const std::string& code, const Json::Value& message,
                                       domein::Bestandstype bestandstype);

private:
    applicatie::GenereerDocumentHandler* handler_;
};

// The header Accept chooses the kind of file, so another kind needs no new path.
// Word when the header asks for it, and PDF in every other case.
[[nodiscard]] domein::Bestandstype chooseBestandstype(const std::string& accept);
[[nodiscard]] std::string contentType(domein::Bestandstype bestandstype);

} // namespace icde::rest

#endif // API_REST_GENEREERDOCUMENTCONTROLLER_HPP
