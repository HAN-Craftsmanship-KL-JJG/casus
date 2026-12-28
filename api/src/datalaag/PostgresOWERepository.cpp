#include "PostgresOWERepository.hpp"

#include <drogon/orm/DbClient.h>

#include <map>
#include <memory>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

#include "Beoordelingscriterium.hpp"
#include "EVL.hpp"
#include "Les.hpp"
#include "OWE.hpp"
#include "OWELoader.hpp"
#include "OWEOnderdeel.hpp"
#include "Planning.hpp"
#include "SoortToetsmoment.hpp"
#include "Toetsmoment.hpp"
#include "transaction.hpp"

namespace icde::datalaag {

namespace {

// The fields that wijzigVeld can change, each with its own UPDATE.
// SQL has no parameter for the name of a table or column.
// A text from the user must never become a part of the SQL (SQL injection), so it only selects one
// of these statements.
// Each statement compares the old value and writes the new one in one step (K8).
// PostgreSQL then lets only the first of two users change the field (Optimistic Offline Lock).
const std::map<std::string, std::string>& updates() {
    static const std::map<std::string, std::string> all{
        {
            "OWE.naam",
            "UPDATE owe SET naam = $3 "
            "WHERE owe_id::text = $1 AND naam IS NOT DISTINCT FROM $2",
        },
        {
            "OWE.studiepunten",
            "UPDATE owe SET studiepunten = $3::text::integer "
            "WHERE owe_id::text = $1 AND studiepunten::text IS NOT DISTINCT FROM $2",
        },
        {
            "OWE.aantalWeken",
            "UPDATE owe SET aantal_weken = $3::text::integer "
            "WHERE owe_id::text = $1 AND aantal_weken::text IS NOT DISTINCT FROM $2",
        },
        {
            "EVL.naam",
            "UPDATE evl SET naam = $3 "
            "WHERE evl_id::text = $1 AND naam IS NOT DISTINCT FROM $2",
        },
        {
            "EVL.studiepunten",
            "UPDATE evl SET studiepunten = $3::text::integer "
            "WHERE evl_id::text = $1 AND studiepunten::text IS NOT DISTINCT FROM $2",
        },
        {
            "OWEOnderdeel.gedeeld",
            "UPDATE onderdeel SET gedeeld = $3::text::boolean "
            "WHERE onderdeel_id::text = $1 "
            "AND gedeeld::text IS NOT DISTINCT FROM $2",
        },
    };
    return all;
}

std::string storeOWERow(drogon::orm::DbClient& database, const domein::OWE& owe) {
    if (!owe.id().empty()) {
        return owe.id();
    }
    return database
        .execSqlSync("INSERT INTO owe (code, naam, studiepunten, aantal_weken, opleiding_naam) "
                     "VALUES ($1, $2, $3, $4, $5) RETURNING owe_id",
                     owe.code(), owe.naam(), owe.studiepunten(), owe.planning().aantalWeken(),
                     owe.opleidingNaam())
        .at(0)
        .at("owe_id")
        .as<std::string>();
}

// One statement for both tables of an onderdeel (Class Table Inheritance).
// The WITH part makes the row in onderdeel, and its new id goes into the row of the kind.
void storeLes(drogon::orm::DbClient& database, const std::string& oweId, const domein::Les& les) {
    const auto rows = database.execSqlSync(
        "WITH added AS (INSERT INTO onderdeel DEFAULT VALUES RETURNING onderdeel_id) "
        "INSERT INTO les (onderdeel_id, naam, onderwijsweek, beschrijving, owe_id) "
        "SELECT onderdeel_id, $1::text, $2::integer, $3::text, $4::text::uuid FROM added "
        "RETURNING onderdeel_id",
        les.naam(), les.onderwijsweek(), les.beschrijving(), oweId);
    const auto lesId = rows.at(0).at("onderdeel_id").as<std::string>();
    for (const std::shared_ptr<domein::Beoordelingscriterium>& criterium : les.criteria()) {
        database.execSqlSync("INSERT INTO les_criterium (les_id, criterium_id) VALUES ($1, $2)",
                             lesId, criterium->id());
    }
}

void storeToetsmoment(drogon::orm::DbClient& database, const std::string& oweId,
                      const domein::Toetsmoment& toetsmoment) {
    const std::string soort =
        toetsmoment.soortToetsmoment() == domein::SoortToetsmoment::TOETS ? "TOETS" : "OPDRACHT";
    const auto rows = database.execSqlSync(
        "WITH added AS (INSERT INTO onderdeel DEFAULT VALUES RETURNING onderdeel_id) "
        "INSERT INTO toetsmoment (onderdeel_id, naam, soort, startweek, deadlineweek, owe_id) "
        "SELECT onderdeel_id, $1::text, $2::text, $3::integer, $4::integer, $5::text::uuid "
        "FROM added RETURNING onderdeel_id",
        toetsmoment.naam(), soort, toetsmoment.startweek(), toetsmoment.deadlineweek(), oweId);
    const auto toetsmomentId = rows.at(0).at("onderdeel_id").as<std::string>();
    for (const auto& criterium : toetsmoment.criteria()) {
        database.execSqlSync(
            "INSERT INTO toetsmoment_criterium (toetsmoment_id, criterium_id) VALUES ($1, $2)",
            toetsmomentId, criterium->id());
    }
}

} // namespace

PostgresOWERepository::PostgresOWERepository(drogon::orm::DbClientPtr database)
    : database_(std::move(database)) {}

std::shared_ptr<domein::OWE> PostgresOWERepository::zoek(const std::string& code) const {
    std::vector<std::shared_ptr<domein::OWE>> owes;
    inTransaction(*database_, [&owes, &code](drogon::orm::DbClient& transaction) {
        owes = OWELoader{transaction}.loadOWEs(
            transaction.execSqlSync("SELECT * FROM owe WHERE code = $1", code));
    });
    return owes.empty() ? nullptr : owes.front();
}

std::vector<std::shared_ptr<domein::OWE>> PostgresOWERepository::zoekAlle() const {
    std::vector<std::shared_ptr<domein::OWE>> owes;
    inTransaction(*database_, [&owes](drogon::orm::DbClient& transaction) {
        owes = OWELoader{transaction}.loadOWEs(
            transaction.execSqlSync("SELECT * FROM owe ORDER BY code"));
    });
    return owes;
}

std::vector<std::shared_ptr<domein::OWEOnderdeel>>
PostgresOWERepository::zoekGedeeldeOnderdelen() const {
    std::vector<std::shared_ptr<domein::OWEOnderdeel>> onderdelen;
    inTransaction(*database_, [&onderdelen](drogon::orm::DbClient& transaction) {
        std::vector<std::string> onderdeelIds;
        for (const auto& row : transaction.execSqlSync(
                 "SELECT onderdeel_id FROM onderdeel WHERE gedeeld ORDER BY onderdeel_id")) {
            onderdeelIds.push_back(row.at("onderdeel_id").as<std::string>());
        }
        onderdelen = OWELoader{transaction}.loadOnderdelen(onderdeelIds);
    });
    return onderdelen;
}

std::shared_ptr<domein::OWEOnderdeel>
PostgresOWERepository::zoekGedeeldOnderdeel(const std::string& onderdeelId) const {
    std::shared_ptr<domein::OWEOnderdeel> onderdeel;
    inTransaction(*database_, [&onderdeel, &onderdeelId](drogon::orm::DbClient& transaction) {
        // Compares as text, because PostgreSQL gives an error for a uuid that is not valid.
        // For the user such an id is an onderdeel that does not exist.
        const auto rows = transaction.execSqlSync(
            "SELECT onderdeel_id FROM onderdeel WHERE gedeeld AND onderdeel_id::text = lower($1)",
            onderdeelId);
        if (!rows.empty()) {
            onderdeel = OWELoader{transaction}
                            .loadOnderdelen({rows.at(0).at("onderdeel_id").as<std::string>()})
                            .front();
        }
    });
    return onderdeel;
}

bool PostgresOWERepository::wordtHergebruikt(const std::string& onderdeelId) const {
    return !database_
                ->execSqlSync("SELECT 1 FROM owe_onderdeel WHERE onderdeel_id::text = $1 LIMIT 1",
                              onderdeelId)
                .empty();
}

// An empty id means new, see OnderdeelData. OWERepository tells why the rest is skipped.
void PostgresOWERepository::bewaar(const domein::OWE& owe) {
    inTransaction(*database_, [&owe](drogon::orm::DbClient& transaction) {
        const std::string oweId = storeOWERow(transaction, owe);
        for (const auto& evl : owe.evls()) {
            if (evl->id().empty()) {
                transaction.execSqlSync(
                    "INSERT INTO evl (naam, studiepunten, owe_id) VALUES ($1, $2, $3)", evl->naam(),
                    evl->studiepunten(), oweId);
            }
        }
        for (const auto& les : owe.planning().ownLessen()) {
            if (les->id().empty()) {
                storeLes(transaction, oweId, *les);
            }
        }
        for (const auto& toetsmoment : owe.planning().ownToetsmomenten()) {
            if (toetsmoment->id().empty()) {
                storeToetsmoment(transaction, oweId, *toetsmoment);
            }
        }
        for (const auto& onderdeel : owe.listReusedOnderdelen()) {
            transaction.execSqlSync("INSERT INTO owe_onderdeel (owe_id, onderdeel_id) "
                                    "VALUES ($1, $2) ON CONFLICT DO NOTHING",
                                    oweId, onderdeel->id());
        }
    });
}

// OWERepository gives these parameters.
// NOLINTNEXTLINE(bugprone-easily-swappable-parameters)
bool PostgresOWERepository::wijzigVeld(const std::string& objectId, const std::string& veld,
                                       const std::string& oudeWaarde,
                                       const std::string& nieuweWaarde) {
    const auto update = updates().find(veld);
    if (update == updates().end()) {
        // A mistake in our own code, not of the user, so no OngeldigeInvoerException.
        throw std::logic_error{"wijzigVeld does not know the field " + veld};
    }
    return database_->execSqlSync(update->second, objectId, oudeWaarde, nieuweWaarde)
               .affectedRows() == 1;
}

void PostgresOWERepository::verwijder(const domein::OWE& owe) {
    inTransaction(*database_, [&owe](drogon::orm::DbClient& transaction) {
        // First the onderdelen: the database refuses to delete an OWE that still has them.
        transaction.execSqlSync(
            "DELETE FROM onderdeel WHERE onderdeel_id IN ("
            "SELECT onderdeel_id FROM leeruitkomst JOIN evl USING (evl_id) WHERE owe_id = $1 "
            "UNION SELECT onderdeel_id FROM beoordelingsdimensie WHERE owe_id = $1 "
            "UNION SELECT onderdeel_id FROM les WHERE owe_id = $1 "
            "UNION SELECT onderdeel_id FROM toetsmoment WHERE owe_id = $1)",
            owe.id());
        transaction.execSqlSync("DELETE FROM owe WHERE owe_id = $1", owe.id());
    });
}

void PostgresOWERepository::verwijderEVL(const domein::EVL& evl) {
    database_->execSqlSync("DELETE FROM evl WHERE evl_id = $1", evl.id());
}

} // namespace icde::datalaag
