#include "ControleerConsistentieController.hpp"

#include <json/value.h>

#include <string>

#include "ControleerConsistentieHandler.hpp"
#include "Overtreding.hpp"

namespace icde::rest {

ControleerConsistentieController::ControleerConsistentieController(
    const applicatie::ControleerConsistentieHandler& handler)
    : handler_(&handler) {}

Json::Value ControleerConsistentieController::controleer(const std::string& code) const {
    Json::Value violations{Json::arrayValue};
    for (const auto& overtreding : handler_->controleer(code)) {
        Json::Value item;
        item["rule"] = overtreding.regel();
        item["message"] = overtreding.melding();
        violations.append(item);
    }
    return violations;
}

} // namespace icde::rest
