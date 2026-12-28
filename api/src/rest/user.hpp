// Pattern: Data Transfer Object, the logged-in user.

#ifndef API_REST_USER_HPP
#define API_REST_USER_HPP

#include <json/value.h>

#include <string>
#include <vector>

namespace icde::rest {

// The logged-in user, as the proxy passes it in headers. See docs/login.md.
struct LoggedInUser {
    // X-Auth-Request-User: the fixed ID of the account in Pocket ID.
    std::string id;
    // X-Auth-Request-Email.
    std::string email;
    // X-Auth-Request-Preferred-Username.
    std::string name;
    // X-Auth-Request-Groups: group names, separated by commas.
    std::string groups;
};

// "guest,developers" becomes "guest" and "developers".
[[nodiscard]] std::vector<std::string> splitGroups(const std::string& groups);

// The answer of GET /api/user.
Json::Value makeUser(const LoggedInUser& user);

} // namespace icde::rest

#endif // API_REST_USER_HPP
