// Pattern: Remote Facade, the endpoints of UC07.

#ifndef API_REST_REUSEPARTCONTROLLER_HPP
#define API_REST_REUSEPARTCONTROLLER_HPP

#include <json/value.h>

#include <string>

#include "ReusePartHandler.hpp"

namespace icde::rest {

// Translates the REST calls of UC07 to calls of ReusePartHandler,
// and the result to JSON.
// It has no business rules (Remote Facade).
class ReusePartController {
public:
    explicit ReusePartController(application::ReusePartHandler& handler);

    [[nodiscard]] Json::Value getSharedParts(const std::string& code) const;

    void reusePart(const std::string& code, const std::string& partId);

    void removeReusedPart(const std::string& code, const std::string& partId);

    void copyPart(const std::string& code, const Json::Value& message);

private:
    application::ReusePartHandler* handler_;
};

} // namespace icde::rest

#endif // API_REST_REUSEPARTCONTROLLER_HPP
