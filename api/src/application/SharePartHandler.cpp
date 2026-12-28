#include "SharePartHandler.hpp"

#include <string>

#include "CourseUnitRepository.hpp"

namespace icde::application {

SharePartHandler::SharePartHandler(domain::CourseUnitRepository& courseUnits)
    : courseUnits_(&courseUnits) {}

void SharePartHandler::share(
    const std::string& /*courseUnitCode*/,
    const std::string& /*partId*/
) {}

} // namespace icde::application
