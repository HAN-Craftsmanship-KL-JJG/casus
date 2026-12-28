// Pattern: none, a helper function for main.cpp and the integration tests.

#include "connectDatabase.hpp"

#include <drogon/orm/DbClient.h>

#include <cstddef>

namespace icde::data {

// libpq reads the variables that start with PG by itself.
// The search_path lets every query find its tables in the schema public_en,
// see db/README.md.
drogon::orm::DbClientPtr connectDatabase(std::size_t connections) {
    return drogon::orm::DbClient::newPgClient(
        "options='-c search_path=public_en'",
        connections
    );
}

} // namespace icde::data
