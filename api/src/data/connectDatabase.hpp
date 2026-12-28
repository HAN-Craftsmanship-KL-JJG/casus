// Pattern: none, a helper function for main.cpp and the integration tests.

#ifndef API_DATA_CONNECTDATABASE_HPP
#define API_DATA_CONNECTDATABASE_HPP

#include <drogon/orm/DbClient.h>

#include <cstddef>

namespace icde::data {

// Connects to the database of PGHOST, PGDATABASE, PGUSER and PGPASSWORD.
// In one place, so the program and the tests use the same schema.
[[nodiscard]] drogon::orm::DbClientPtr connectDatabase(std::size_t connections);

} // namespace icde::data

#endif // API_DATA_CONNECTDATABASE_HPP
