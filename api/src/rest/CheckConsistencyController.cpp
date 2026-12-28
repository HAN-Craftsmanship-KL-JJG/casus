// Pattern: Remote Facade, the endpoints of UC05.

#include "CheckConsistencyController.hpp"

#include <json/value.h>

#include <string>

#include "CheckConsistencyHandler.hpp"
#include "Violation.hpp"

namespace icde::rest {

CheckConsistencyController::CheckConsistencyController(
    const application::CheckConsistencyHandler& handler
)
    : handler_(&handler) {}

Json::Value CheckConsistencyController::check(const std::string& code) const {
    Json::Value violations{Json::arrayValue};
    for (const auto& violation : handler_->check(code)) {
        Json::Value item;
        item["rule"] = violation.rule();
        item["message"] = violation.message();
        violations.append(item);
    }
    return violations;
}

} // namespace icde::rest
