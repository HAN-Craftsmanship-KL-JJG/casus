// Pattern: Data Transfer Object, the logged-in user.

#include "user.hpp"

#include <json/value.h>

#include <cstddef>
#include <iostream>
#include <string>
#include <vector>

namespace icde::rest {

std::vector<std::string> splitGroups(const std::string& groups) {
    std::vector<std::string> names;
    std::size_t begin = 0;
    while (begin < groups.size()) {
        std::size_t end = groups.find(',', begin);
        if (end == std::string::npos) {
            end = groups.size();
        }
        if (end > begin) {
            names.push_back(groups.substr(begin, end - begin));
        }
        begin = end + 1;
    }
    return names;
}

Json::Value makeUser(const LoggedInUser& user) {
    std::cout << "rest: makeUser answers GET /api/user" << '\n' << std::flush;
    Json::Value answer;
    answer["id"] = user.id;
    answer["email"] = user.email;
    answer["name"] = user.name;
    answer["groups"] = Json::Value{Json::arrayValue};
    for (const auto& name : splitGroups(user.groups)) {
        answer["groups"].append(name);
    }
    return answer;
}

} // namespace icde::rest
