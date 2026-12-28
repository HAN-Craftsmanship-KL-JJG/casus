// Pattern: Remote Facade, the endpoints of UC08.

#include "ViewCoverageController.hpp"

#include <json/value.h>

#include "Programme.hpp"
#include "ViewCoverageHandler.hpp"

namespace icde::rest {

ViewCoverageController::ViewCoverageController(
    const application::ViewCoverageHandler& handler
)
    : handler_(&handler) {}

Json::Value ViewCoverageController::getProgrammes() const {
    Json::Value programmes{Json::arrayValue};
    for (const auto& programme : handler_->getProgrammes()) {
        Json::Value item;
        item["name"] = programme.name();
        programmes.append(item);
    }
    return programmes;
}

} // namespace icde::rest
