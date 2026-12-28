// Pattern: none, a helper function for the repositories.

#include "transaction.hpp"

#include <drogon/orm/DbClient.h>

#include <chrono>
#include <functional>
#include <future>
#include <memory>
#include <stdexcept>

namespace icde::data {

namespace {

constexpr std::chrono::seconds commitTimeout{10};

} // namespace

void inTransaction(
    drogon::orm::DbClient& database,
    const std::function<void(drogon::orm::DbClient&)>& action
) {
    // Shared with the callback, because after a timeout the
    // callback can still come.
    const auto saved = std::make_shared<std::promise<bool>>();
    auto result = saved->get_future();
    auto transaction = database.newTransaction([saved](bool succeeded) {
        saved->set_value(succeeded);
    });
    try {
        // Every query sees the same moment, also when another user stores
        // something in between.
        // So a course unit that takes several queries to load
        // always fits together.
        transaction->execSqlSync(
            "SET TRANSACTION ISOLATION LEVEL REPEATABLE READ"
        );
        action(*transaction);
    } catch (...) {
        transaction->rollback();
        throw;
    }
    transaction.reset();
    if (result.wait_for(commitTimeout) != std::future_status::ready ||
        !result.get()) {
        throw std::runtime_error{"The database did not confirm the commit"};
    }
}

} // namespace icde::data
