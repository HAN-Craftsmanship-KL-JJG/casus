// Pattern: Remote Facade, the endpoints of UC08.

#ifndef API_REST_VIEWCOVERAGECONTROLLER_HPP
#define API_REST_VIEWCOVERAGECONTROLLER_HPP

#include <json/value.h>

#include <string>

#include "ViewCoverageHandler.hpp"

namespace icde::rest {

// Translates the REST calls of UC08 to calls of ViewCoverageHandler,
// and the result to JSON.
// It has no business rules (Remote Facade).
class ViewCoverageController {
public:
    explicit ViewCoverageController(
        const application::ViewCoverageHandler& handler
    );

    // The answer of GET /api/programmes, such as [{"name": "HBO-ICT"}].
    [[nodiscard]] Json::Value getProgrammes() const;

    [[nodiscard]] Json::Value getCoverage(
        const std::string& programmeName
    ) const;

private:
    // A pointer, not a reference, so the controller can be copied (C.12).
    const application::ViewCoverageHandler* handler_;
};

} // namespace icde::rest

#endif // API_REST_VIEWCOVERAGECONTROLLER_HPP
