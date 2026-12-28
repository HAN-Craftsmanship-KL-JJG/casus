// Pattern: tests a Data Transfer Object.

#include "status.hpp"

#include <gtest/gtest.h>
#include <json/value.h>

TEST(StatusTest, ReportsNameAndVersion) {
    const Json::Value status = icde::rest::makeStatus();

    EXPECT_EQ(status["name"].asString(), "icde-api");
    EXPECT_EQ(status["version"].asString(), ICDE_VERSION);
}
