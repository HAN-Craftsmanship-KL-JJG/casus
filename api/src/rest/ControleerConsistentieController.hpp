#ifndef API_REST_CONTROLEERCONSISTENTIECONTROLLER_HPP
#define API_REST_CONTROLEERCONSISTENTIECONTROLLER_HPP

#include <json/value.h>

#include <string>

#include "ControleerConsistentieHandler.hpp"

namespace icde::rest {

// Translates the REST call of UC05 to a call of ControleerConsistentieHandler (Remote Facade).
class ControleerConsistentieController {
public:
    explicit ControleerConsistentieController(
        const applicatie::ControleerConsistentieHandler& handler);

    // An empty list means that the OWE is consistent (flow 3A).
    [[nodiscard]] Json::Value controleer(const std::string& code) const;

private:
    const applicatie::ControleerConsistentieHandler* handler_;
};

} // namespace icde::rest

#endif // API_REST_CONTROLEERCONSISTENTIECONTROLLER_HPP
