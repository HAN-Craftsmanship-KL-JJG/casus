#ifndef API_REST_BEHEEROWECONTROLLER_HPP
#define API_REST_BEHEEROWECONTROLLER_HPP

#include <json/value.h>

#include <string>

#include "BeheerOWEHandler.hpp"

namespace icde::rest {

// Translates the REST calls of UC01 to calls of BeheerOWEHandler, and the result to JSON.
// It has no business rules (Remote Facade).
// A change gives no JSON back: the user interface asks for the OWE again, and then also sees the
// changes of others.
class BeheerOWEController {
public:
    explicit BeheerOWEController(applicatie::BeheerOWEHandler& handler);

    [[nodiscard]] Json::Value listOWEs(const std::string& opleidingNaam) const;
    [[nodiscard]] Json::Value getOWE(const std::string& code) const;
    void maakOWE(const Json::Value& message);
    void toevoegenEVL(const std::string& code, const Json::Value& message);
    // Throws a ConflictException when another user changed the field first (K8).
    void changeOWE(const std::string& code, const Json::Value& message);
    void verwijderEVL(const std::string& code, const std::string& evlNaam);
    void verwijderOWE(const std::string& code);

private:
    applicatie::BeheerOWEHandler* handler_;
};

} // namespace icde::rest

#endif // API_REST_BEHEEROWECONTROLLER_HPP
