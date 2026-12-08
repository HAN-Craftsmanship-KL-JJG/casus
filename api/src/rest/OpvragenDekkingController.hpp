#ifndef API_REST_OPVRAGENDEKKINGCONTROLLER_HPP
#define API_REST_OPVRAGENDEKKINGCONTROLLER_HPP

#include <json/value.h>

#include "OpvragenDekkingHandler.hpp"

namespace icde::rest {

// Translates the REST calls of UC08 to calls of OpvragenDekkingHandler, and the result to JSON.
// It has no business rules (Remote Facade).
class OpvragenDekkingController {
public:
    explicit OpvragenDekkingController(const applicatie::OpvragenDekkingHandler& handler);

    // The answer of GET /api/opleidingen, such as [{"naam": "HBO-ICT"}].
    [[nodiscard]] Json::Value geefOpleidingen() const;

private:
    // A pointer, not a reference, so the controller can be copied (C.12).
    const applicatie::OpvragenDekkingHandler* handler_;
};

} // namespace icde::rest

#endif // API_REST_OPVRAGENDEKKINGCONTROLLER_HPP
