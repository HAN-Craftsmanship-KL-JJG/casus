#ifndef API_REST_GEBRUIKER_HPP
#define API_REST_GEBRUIKER_HPP

#include <json/value.h>

#include <string>

namespace icde::rest {

// The logged-in user, as the proxy passes it in headers. See docs/login.md.
struct IngelogdeGebruiker {
    std::string id;      // X-Auth-Request-User: the fixed ID of the account in Pocket ID
    std::string email;   // X-Auth-Request-Email
    std::string naam;    // X-Auth-Request-Preferred-Username
    std::string groepen; // X-Auth-Request-Groups: group names, separated by commas
};

// The answer of GET /api/gebruiker.
Json::Value makeGebruiker(const IngelogdeGebruiker& gebruiker);

} // namespace icde::rest

#endif // API_REST_GEBRUIKER_HPP
