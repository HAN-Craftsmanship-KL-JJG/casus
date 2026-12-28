// Pattern: Repository and Data Mapper, for programmes.

#include "PostgresProgrammeRepository.hpp"

#include <drogon/orm/DbClient.h>
#include <drogon/orm/Result.h>

#include <optional>
#include <string>
#include <utility>
#include <vector>

#include "Programme.hpp"

namespace icde::data {

PostgresProgrammeRepository::PostgresProgrammeRepository(
    drogon::orm::DbClientPtr database
)
    : database_(std::move(database)) {}

std::optional<domain::Programme> PostgresProgrammeRepository::find(
    const std::string& name
) const {
    const drogon::orm::Result rows = database_->execSqlSync(
        "SELECT name FROM programme WHERE name = $1",
        name
    );
    if (rows.empty()) {
        return std::nullopt;
    }
    return domain::Programme{rows.at(0).at("name").as<std::string>()};
}

std::vector<domain::Programme> PostgresProgrammeRepository::findAll() const {
    const drogon::orm::Result rows =
        database_->execSqlSync("SELECT name FROM programme ORDER BY name");
    std::vector<domain::Programme> programmes;
    programmes.reserve(rows.size());
    for (const auto& row : rows) {
        programmes.emplace_back(row.at("name").as<std::string>());
    }
    return programmes;
}

} // namespace icde::data
