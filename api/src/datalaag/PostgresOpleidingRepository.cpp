#include "PostgresOpleidingRepository.hpp"

#include <drogon/orm/DbClient.h>
#include <drogon/orm/Result.h>

#include <optional>
#include <string>
#include <utility>
#include <vector>

#include "Opleiding.hpp"

namespace icde::datalaag {

PostgresOpleidingRepository::PostgresOpleidingRepository(drogon::orm::DbClientPtr database)
    : database_(std::move(database)) {}

std::optional<domein::Opleiding> PostgresOpleidingRepository::zoek(const std::string& naam) const {
    const drogon::orm::Result rijen =
        database_->execSqlSync("SELECT naam FROM opleiding WHERE naam = $1", naam);
    if (rijen.empty()) {
        return std::nullopt;
    }
    return domein::Opleiding{rijen.at(0).at("naam").as<std::string>()};
}

std::vector<domein::Opleiding> PostgresOpleidingRepository::zoekAlle() const {
    const drogon::orm::Result rijen =
        database_->execSqlSync("SELECT naam FROM opleiding ORDER BY naam");
    std::vector<domein::Opleiding> opleidingen;
    opleidingen.reserve(rijen.size());
    for (const auto& rij : rijen) {
        opleidingen.emplace_back(rij.at("naam").as<std::string>());
    }
    return opleidingen;
}

} // namespace icde::datalaag
