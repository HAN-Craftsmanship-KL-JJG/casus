#include "PostgresProgrammeRepository.hpp"

#include <drogon/orm/DbClient.h>
#include <drogon/orm/Result.h>

#include <optional>
#include <string>
#include <utility>
#include <vector>

#include "Programme.hpp"

namespace icde::data {

PostgresProgrammeRepository::PostgresProgrammeRepository(drogon::orm::DbClientPtr database)
    : database_(std::move(database)) {}

std::optional<domain::Programme> PostgresProgrammeRepository::find(const std::string& name) const {
    const drogon::orm::Result rows =
        database_->execSqlSync("SELECT naam FROM opleiding WHERE naam = $1", name);
    if (rows.empty()) {
        return std::nullopt;
    }
    return domain::Programme{rows.at(0).at("naam").as<std::string>()};
}

std::vector<domain::Programme> PostgresProgrammeRepository::findAll() const {
    const drogon::orm::Result rows =
        database_->execSqlSync("SELECT naam FROM opleiding ORDER BY naam");
    std::vector<domain::Programme> programmes;
    programmes.reserve(rows.size());
    for (const auto& row : rows) {
        programmes.emplace_back(row.at("naam").as<std::string>());
    }
    return programmes;
}

} // namespace icde::data
