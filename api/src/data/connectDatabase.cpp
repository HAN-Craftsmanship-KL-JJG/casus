// Pattern: none, a helper function for main.cpp and the integration tests.

#include "connectDatabase.hpp"

#include <drogon/orm/DbClient.h>

#include <cstddef>

namespace icde::data {

// An empty connection string makes libpq read the variables that start with PG.
drogon::orm::DbClientPtr connectDatabase(std::size_t connections) {
    return drogon::orm::DbClient::newPgClient("", connections);
}

} // namespace icde::data
