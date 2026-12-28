// Pattern: Remote Facade, the endpoints of UC05.

#ifndef API_REST_CHECKCONSISTENCYCONTROLLER_HPP
#define API_REST_CHECKCONSISTENCYCONTROLLER_HPP

#include <json/value.h>

#include <string>

#include "CheckConsistencyHandler.hpp"

namespace icde::rest {

// Translates the REST call of UC05 to a call of
// CheckConsistencyHandler (Remote Facade).
class CheckConsistencyController {
public:
    explicit CheckConsistencyController(
        const application::CheckConsistencyHandler& handler
    );

    // An empty list means that the course unit is consistent (flow 3A).
    [[nodiscard]] Json::Value check(const std::string& code) const;

private:
    const application::CheckConsistencyHandler* handler_;
};

} // namespace icde::rest

#endif // API_REST_CHECKCONSISTENCYCONTROLLER_HPP
