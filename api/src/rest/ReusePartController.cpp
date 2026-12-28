// Pattern: Remote Facade, the endpoints of UC07.

#include "ReusePartController.hpp"

#include <json/value.h>

#include <string>

#include "CourseUnitPart.hpp"
#include "ReusePartHandler.hpp"
#include "answer.hpp"
#include "courseUnitJson.hpp"

namespace icde::rest {

ReusePartController::ReusePartController(application::ReusePartHandler& handler)
    : handler_(&handler) {}

Json::Value ReusePartController::getSharedParts(const std::string& code) const {
    Json::Value parts{Json::arrayValue};
    for (const domain::CourseUnitPartPtr& part :
         handler_->getSharedParts(code)) {
        parts.append(makeSharedPart(*part));
    }
    return parts;
}

void ReusePartController::reusePart(
    const std::string& code,
    const std::string& partId
) {
    handler_->reusePart(code, partId);
}

void ReusePartController::removeReusedPart(
    const std::string& code,
    const std::string& partId
) {
    handler_->removeReusedPart(code, partId);
}

void ReusePartController::copyPart(
    const std::string& code,
    const Json::Value& message
) {
    handler_->copyPart(code, readText(message, "partId"));
}

} // namespace icde::rest
