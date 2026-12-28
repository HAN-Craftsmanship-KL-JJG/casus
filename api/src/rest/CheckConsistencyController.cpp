// Pattern: Remote Facade, the endpoints of UC05.

#include "CheckConsistencyController.hpp"

#include <json/value.h>

#include <string>

#include "CheckConsistencyHandler.hpp"
#include "violationJson.hpp"

namespace icde::rest {

CheckConsistencyController::CheckConsistencyController(
    const application::CheckConsistencyHandler& handler
)
    : handler_(&handler) {}

Json::Value CheckConsistencyController::check(const std::string& code) const {
    return makeViolations(handler_->check(code));
}

} // namespace icde::rest
