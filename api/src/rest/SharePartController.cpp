// Pattern: Remote Facade, the endpoints of UC09.

#include "SharePartController.hpp"

#include <string>

#include "SharePartHandler.hpp"

namespace icde::rest {

SharePartController::SharePartController(application::SharePartHandler& handler)
    : handler_(&handler) {}

void SharePartController::share(
    const std::string& code,
    const std::string& partId
) {
    handler_->share(code, partId);
}

} // namespace icde::rest
