// Pattern: Remote Facade, who may call an operation.

#ifndef API_REST_ACCESS_HPP
#define API_REST_ACCESS_HPP

#include <cstdint>
#include <optional>
#include <vector>

#include "answer.hpp"
#include "user.hpp"

namespace icde::rest {

// The actors of the design document (C1). Each one is a group in Pocket ID.
// The domain does not know them: who may call the API is no rule of education.
enum class Role : std::uint8_t {
    COURSE_DEVELOPER,
    PROGRAMME_COORDINATOR,
    FUNCTIONAL_ADMINISTRATOR,
    GUEST,
};

using Roles = std::vector<Role>;

// For the operations that only read data.
[[nodiscard]] Roles everyRole();

// The answer when the user may not call the operation: 401 without a login,
// 403 without one of the roles. Empty when the user may call it.
[[nodiscard]] std::optional<Answer> refuse(
    const LoggedInUser& user,
    const Roles& allowed
);

} // namespace icde::rest

#endif // API_REST_ACCESS_HPP
