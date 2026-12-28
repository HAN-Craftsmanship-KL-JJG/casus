// Pattern: Remote Facade, who may call an operation.

#include "access.hpp"

#include <algorithm>
#include <optional>
#include <string_view>

#include "answer.hpp"
#include "user.hpp"

namespace icde::rest {

namespace {

constexpr int notLoggedIn = 401;
constexpr int notAllowed = 403;

// infra/setup.sh makes the groups with these names.
std::string_view groupName(Role role) {
    switch (role) {
    case Role::COURSE_DEVELOPER:
        return "course-developer";
    case Role::PROGRAMME_COORDINATOR:
        return "programme-coordinator";
    case Role::FUNCTIONAL_ADMINISTRATOR:
        return "functional-administrator";
    case Role::GUEST:
        return "guest";
    }
    return "";
}

} // namespace

Roles everyRole() {
    return {
        Role::COURSE_DEVELOPER,
        Role::PROGRAMME_COORDINATOR,
        Role::FUNCTIONAL_ADMINISTRATOR,
        Role::GUEST,
    };
}

std::optional<Answer> refuse(const LoggedInUser& user, const Roles& allowed) {
    if (user.id.empty()) {
        return Answer{.status = notLoggedIn, .body = {}};
    }
    const auto groups = splitGroups(user.groups);
    const bool hasRole = std::ranges::any_of(allowed, [&groups](Role role) {
        return std::ranges::find(groups, groupName(role)) != groups.end();
    });
    if (hasRole) {
        return std::nullopt;
    }
    return makeError(
        notAllowed,
        "Your account does not have the role for this."
    );
}

} // namespace icde::rest
