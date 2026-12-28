// Pattern: none, a helper function for the repositories.

#ifndef API_DATA_TRANSACTION_HPP
#define API_DATA_TRANSACTION_HPP

#include <drogon/orm/DbClient.h>

#include <functional>

namespace icde::data {

// Runs the action in one database transaction, and waits until PostgreSQL
// has stored the result.
// When the action throws, nothing is stored.
//
// Drogon itself commits in the background when the
// transaction object disappears.
// Without this function a failed commit is only a line in the log, and
// the user sees "saved".
void inTransaction(
    drogon::orm::DbClient& database,
    const std::function<void(drogon::orm::DbClient&)>& action
);

} // namespace icde::data

#endif // API_DATA_TRANSACTION_HPP
