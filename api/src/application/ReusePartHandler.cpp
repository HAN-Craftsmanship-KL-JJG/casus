#include "ReusePartHandler.hpp"

#include <string>
#include <vector>

#include "CourseUnitPart.hpp"
#include "CourseUnitRepository.hpp"

namespace icde::application {

ReusePartHandler::ReusePartHandler(domain::CourseUnitRepository& courseUnits)
    : courseUnits_(&courseUnits) {}

std::vector<domain::CourseUnitPartPtr> ReusePartHandler::getSharedParts(
    const std::string& courseUnitCode
) const {
    [[maybe_unused]] const auto found = courseUnits_->find(courseUnitCode);
    return {};
}

void ReusePartHandler::reusePart(
    const std::string& /*courseUnitCode*/,
    const std::string& /*partId*/
) {}

void ReusePartHandler::copyPart(
    const std::string& /*courseUnitCode*/,
    const std::string& /*partId*/
) {}

} // namespace icde::application
