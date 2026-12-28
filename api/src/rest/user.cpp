// Pattern: Data Transfer Object, the logged-in user.

#include "user.hpp"

#include <json/value.h>

#include <cstddef>
#include <iostream>
#include <string>

namespace icde::rest {

Json::Value makeUser(const LoggedInUser& user) {
    std::cout << "rest: makeUser answers GET /api/user" << '\n' << std::flush;
    Json::Value answer;
    answer["id"] = user.id;
    answer["email"] = user.email;
    answer["name"] = user.name;

    // "icde,admins" becomes ["icde", "admins"].
    answer["groups"] = Json::Value{Json::arrayValue};
    std::size_t begin = 0;
    while (begin < user.groups.size()) {
        std::size_t end = user.groups.find(',', begin);
        if (end == std::string::npos) {
            end = user.groups.size();
        }
        if (end > begin) {
            answer["groups"].append(user.groups.substr(begin, end - begin));
        }
        begin = end + 1;
    }
    return answer;
}

} // namespace icde::rest
