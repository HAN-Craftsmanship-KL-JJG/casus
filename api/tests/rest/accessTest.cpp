// Pattern: tests the Remote Facade.

#include "access.hpp"

#include <gtest/gtest.h>

#include <string>

using icde::rest::Role;

namespace {

// The status of the refusal for a user with these groups, or 0 when the user
// may call an operation for course developers and guests.
int refusalStatus(const std::string& groups) {
    const auto refusal = icde::rest::refuse(
        {.id = "4b1f", .groups = groups},
        {Role::COURSE_DEVELOPER, Role::GUEST}
    );
    return refusal ? refusal->status : 0;
}

} // namespace

TEST(AccessTest, LetsAUserWithOneOfTheRolesIn) {
    EXPECT_EQ(refusalStatus("course-developer"), 0);
    EXPECT_EQ(refusalStatus("developers,guest"), 0);
}

TEST(AccessTest, RefusesAUserWithoutTheRole) {
    EXPECT_EQ(refusalStatus("functional-administrator"), 403);
    // Only the whole name counts. The team is no role.
    EXPECT_EQ(refusalStatus("developers"), 403);
    EXPECT_EQ(refusalStatus("guests"), 403);
    EXPECT_EQ(refusalStatus(""), 403);
}

TEST(AccessTest, TellsTheUserWhy) {
    const auto refusal = icde::rest::refuse({.id = "4b1f"}, {Role::GUEST});

    if (!refusal) {
        FAIL();
    }
    EXPECT_FALSE(refusal->body["message"].asString().empty());
}

TEST(AccessTest, RefusesARequestWithoutALogin) {
    const auto refusal =
        icde::rest::refuse({.groups = "guest"}, icde::rest::everyRole());

    if (!refusal) {
        FAIL();
    }
    EXPECT_EQ(refusal->status, 401);
}

TEST(AccessTest, RefusesEveryoneWhenAnOperationHasNoRoles) {
    EXPECT_TRUE(
        icde::rest::refuse({.id = "4b1f", .groups = "guest"}, {}).has_value()
    );
}
