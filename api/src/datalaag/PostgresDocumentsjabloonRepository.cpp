#include "PostgresDocumentsjabloonRepository.hpp"

#include <drogon/orm/DbClient.h>
#include <drogon/orm/Row.h>

#include <map>
#include <memory>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

#include "Documentsjabloon.hpp"
#include "SoortDocument.hpp"

namespace icde::datalaag {

namespace {

// The name of each SoortDocument in the database. One table for reading and writing.
const std::map<std::string, domein::SoortDocument>& soortNames() {
    static const std::map<std::string, domein::SoortDocument> all{
        {"OWE_BESCHRIJVING", domein::SoortDocument::OWE_BESCHRIJVING},
        {"EVL_BESCHRIJVING", domein::SoortDocument::EVL_BESCHRIJVING},
        {"TOETSPLANNING", domein::SoortDocument::TOETSPLANNING},
        {"BEOORDELINGSFORMULIER", domein::SoortDocument::BEOORDELINGSFORMULIER},
    };
    return all;
}

std::string nameOf(domein::SoortDocument wanted) {
    for (const auto& [naam, soort] : soortNames()) {
        if (soort == wanted) {
            return naam;
        }
    }
    throw std::logic_error{"This SoortDocument has no name in the database"};
}

std::shared_ptr<domein::Documentsjabloon> makeSjabloon(const drogon::orm::Row& row) {
    std::vector<std::string> onderdelen;
    std::istringstream list{row.at("onderdelen").as<std::string>()};
    for (std::string onderdeel; std::getline(list, onderdeel, ',');) {
        onderdelen.push_back(onderdeel);
    }
    return std::make_shared<domein::Documentsjabloon>(domein::SjabloonData{
        .naam = row.at("naam").as<std::string>(),
        .soortDocument = soortNames().at(row.at("soort_document").as<std::string>()),
        .onderdelen = std::move(onderdelen),
        .opmaak = row.at("opmaak").as<std::string>(),
    });
}

} // namespace

PostgresDocumentsjabloonRepository::PostgresDocumentsjabloonRepository(
    drogon::orm::DbClientPtr database)
    : database_(std::move(database)) {}

std::shared_ptr<domein::Documentsjabloon>
PostgresDocumentsjabloonRepository::zoek(const std::string& naam) const {
    const auto rows =
        database_->execSqlSync("SELECT * FROM documentsjabloon WHERE naam = $1", naam);
    return rows.empty() ? nullptr : makeSjabloon(rows.at(0));
}

std::vector<std::shared_ptr<domein::Documentsjabloon>>
PostgresDocumentsjabloonRepository::zoekAlle() const {
    std::vector<std::shared_ptr<domein::Documentsjabloon>> sjablonen;
    for (const auto& row : database_->execSqlSync("SELECT * FROM documentsjabloon ORDER BY naam")) {
        sjablonen.push_back(makeSjabloon(row));
    }
    return sjablonen;
}

void PostgresDocumentsjabloonRepository::bewaar(const domein::Documentsjabloon& sjabloon) {
    std::string onderdelen;
    for (const auto& onderdeel : sjabloon.onderdelen()) {
        onderdelen += (onderdelen.empty() ? "" : ",") + onderdeel;
    }
    database_->execSqlSync(
        "INSERT INTO documentsjabloon (naam, soort_document, onderdelen, opmaak) "
        "VALUES ($1, $2, $3, $4)",
        sjabloon.naam(), nameOf(sjabloon.soortDocument()), onderdelen, sjabloon.opmaak());
}

} // namespace icde::datalaag
