#include "OpvragenDekkingController.hpp"

#include <json/value.h>

#include "Opleiding.hpp"
#include "OpvragenDekkingHandler.hpp"

namespace icde::rest {

OpvragenDekkingController::OpvragenDekkingController(
    const applicatie::OpvragenDekkingHandler& handler)
    : handler_(&handler) {}

Json::Value OpvragenDekkingController::geefOpleidingen() const {
    Json::Value opleidingen{Json::arrayValue};
    for (const auto& opleiding : handler_->geefOpleidingen()) {
        Json::Value item;
        item["naam"] = opleiding.naam();
        opleidingen.append(item);
    }
    return opleidingen;
}

} // namespace icde::rest
