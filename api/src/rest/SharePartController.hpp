// Pattern: Remote Facade, the endpoints of UC09.

#ifndef API_REST_SHAREPARTCONTROLLER_HPP
#define API_REST_SHAREPARTCONTROLLER_HPP

#include <string>

#include "SharePartHandler.hpp"

namespace icde::rest {

// Translates the REST call of UC09 to a call of SharePartHandler.
// It has no business rules (Remote Facade).
class SharePartController {
public:
    explicit SharePartController(application::SharePartHandler& handler);

    void share(const std::string& code, const std::string& partId);

private:
    application::SharePartHandler* handler_;
};

} // namespace icde::rest

#endif // API_REST_SHAREPARTCONTROLLER_HPP
