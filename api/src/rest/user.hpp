#ifndef API_REST_USER_HPP
#define API_REST_USER_HPP

#include <json/value.h>

#include <string>

namespace icde::rest {

// The logged-in user, as the proxy passes it in headers. See docs/login.md.
struct LoggedInUser {
    std::string id;     // X-Auth-Request-User: the fixed ID of the account in Pocket ID
    std::string email;  // X-Auth-Request-Email
    std::string name;   // X-Auth-Request-Preferred-Username
    std::string groups; // X-Auth-Request-Groups: group names, separated by commas
};

// The answer of GET /api/gebruiker.
Json::Value makeUser(const LoggedInUser& user);

} // namespace icde::rest

#endif // API_REST_USER_HPP
