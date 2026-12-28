#include "OWELoader.hpp"

#include <drogon/orm/DbClient.h>
#include <drogon/orm/Result.h>
#include <drogon/orm/Row.h>

#include <map>
#include <memory>
#include <string>
#include <vector>

#include "Beoordelingscriterium.hpp"
#include "Beoordelingsdimensie.hpp"
#include "EVL.hpp"
#include "Leeruitkomst.hpp"
#include "Les.hpp"
#include "Niveau.hpp"
#include "OWE.hpp"
#include "OWEOnderdeel.hpp"
#include "Planning.hpp"
#include "Rubric.hpp"
#include "SoortToetsmoment.hpp"
#include "Toetsmoment.hpp"

namespace icde::datalaag {

namespace {

// Onderdelen of one kind, by the id of the object they belong to.
template <typename T> using PerOwner = std::map<std::string, std::vector<std::shared_ptr<T>>>;

// Drogon cannot send a list as a parameter.
// So a query gets the ids as one text, and string_to_array splits it.
// The ids come from the database, so they never contain a comma.
std::string asList(const std::vector<std::string>& ids) {
    std::string list;
    for (const auto& onderdeelId : ids) {
        list += (list.empty() ? "" : ",") + onderdeelId;
    }
    return list;
}

std::string text(const drogon::orm::Row& row, const char* column) {
    return row.at(column).as<std::string>();
}

domein::OnderdeelData onderdeelData(const drogon::orm::Row& row) {
    return {.id = text(row, "onderdeel_id"), .gedeeld = row.at("gedeeld").as<bool>()};
}

} // namespace

OWELoader::OWELoader(drogon::orm::DbClient& database) : database_(&database) {}

std::vector<std::shared_ptr<domein::OWE>> OWELoader::loadOWEs(const drogon::orm::Result& rows) {
    std::vector<std::string> oweIds;
    for (const auto& row : rows) {
        oweIds.push_back(text(row, "owe_id"));
    }
    const std::string list = asList(oweIds);

    // Which onderdeel is where: own onderdelen of each kind, and the reused ones.
    // The owner of a leeruitkomst is its EVL, that of the other onderdelen is the OWE.
    const auto places = database_->execSqlSync(
        "SELECT evl_id AS owner, onderdeel_id, false AS reused, nummer AS position "
        "FROM leeruitkomst JOIN evl USING (evl_id) "
        "WHERE owe_id = ANY(string_to_array($1, ',')::uuid[]) "
        "UNION ALL SELECT owe_id, onderdeel_id, false, 0 FROM beoordelingsdimensie "
        "WHERE owe_id = ANY(string_to_array($1, ',')::uuid[]) "
        "UNION ALL SELECT owe_id, onderdeel_id, false, onderwijsweek FROM les "
        "WHERE owe_id = ANY(string_to_array($1, ',')::uuid[]) "
        "UNION ALL SELECT owe_id, onderdeel_id, false, startweek FROM toetsmoment "
        "WHERE owe_id = ANY(string_to_array($1, ',')::uuid[]) "
        "UNION ALL SELECT owe_id, onderdeel_id, true, 0 FROM owe_onderdeel "
        "WHERE owe_id = ANY(string_to_array($1, ',')::uuid[]) "
        "ORDER BY position, onderdeel_id",
        list);
    std::vector<std::string> onderdeelIds;
    for (const auto& place : places) {
        onderdeelIds.push_back(text(place, "onderdeel_id"));
    }
    loadAll(asList(onderdeelIds));

    PerOwner<domein::Leeruitkomst> leeruitkomsten;
    PerOwner<domein::Leeruitkomst> reusedLeeruitkomsten;
    PerOwner<domein::Beoordelingsdimensie> dimensies;
    PerOwner<domein::Beoordelingsdimensie> reusedDimensies;
    std::map<std::string, domein::PlanningData> plannings;
    for (const auto& place : places) {
        const std::string owner = text(place, "owner");
        const std::string onderdeelId = text(place, "onderdeel_id");
        const bool reused = place.at("reused").as<bool>();
        if (leeruitkomsten_.contains(onderdeelId)) {
            (reused ? reusedLeeruitkomsten : leeruitkomsten)[owner].push_back(
                leeruitkomsten_.at(onderdeelId));
        } else if (dimensies_.contains(onderdeelId)) {
            (reused ? reusedDimensies : dimensies)[owner].push_back(dimensies_.at(onderdeelId));
        } else if (lessen_.contains(onderdeelId)) {
            auto& planning = plannings[owner];
            (reused ? planning.hergebruikteLessen : planning.lessen)
                .push_back(lessen_.at(onderdeelId));
        } else {
            auto& planning = plannings[owner];
            (reused ? planning.hergebruikteToetsmomenten : planning.toetsmomenten)
                .push_back(toetsmomenten_.at(onderdeelId));
        }
    }

    PerOwner<domein::EVL> evls;
    for (const auto& row : database_->execSqlSync(
             "SELECT evl_id, naam, studiepunten, owe_id FROM evl "
             "WHERE owe_id = ANY(string_to_array($1, ',')::uuid[]) ORDER BY naam",
             list)) {
        const std::string evlId = text(row, "evl_id");
        evls[text(row, "owe_id")].push_back(std::make_shared<domein::EVL>(
            evlId, row.at("studiepunten").as<int>(), text(row, "naam"), leeruitkomsten[evlId]));
    }

    std::vector<std::shared_ptr<domein::OWE>> owes;
    for (const auto& row : rows) {
        const std::string oweId = text(row, "owe_id");
        owes.push_back(std::make_shared<domein::OWE>(
            domein::OWEData{
                .id = oweId,
                .code = text(row, "code"),
                .naam = text(row, "naam"),
                .opleidingNaam = text(row, "opleiding_naam"),
                .studiepunten = row.at("studiepunten").as<int>(),
            },
            evls[oweId], std::make_shared<domein::Rubric>(dimensies[oweId], reusedDimensies[oweId]),
            std::make_shared<domein::Planning>(row.at("aantal_weken").as<int>(), plannings[oweId]),
            reusedLeeruitkomsten[oweId]));
    }
    return owes;
}

std::vector<std::shared_ptr<domein::OWEOnderdeel>>
OWELoader::loadOnderdelen(const std::vector<std::string>& onderdeelIds) {
    loadAll(asList(onderdeelIds));
    std::vector<std::shared_ptr<domein::OWEOnderdeel>> onderdelen;
    for (const auto& onderdeelId : onderdeelIds) {
        if (leeruitkomsten_.contains(onderdeelId)) {
            onderdelen.push_back(leeruitkomsten_.at(onderdeelId));
        } else if (dimensies_.contains(onderdeelId)) {
            onderdelen.push_back(dimensies_.at(onderdeelId));
        } else if (lessen_.contains(onderdeelId)) {
            onderdelen.push_back(lessen_.at(onderdeelId));
        } else {
            onderdelen.push_back(toetsmomenten_.at(onderdeelId));
        }
    }
    return onderdelen;
}

// The order matters: a criterium points to leeruitkomsten, and the others point to criteria.
void OWELoader::loadAll(const std::string& onderdeelIds) {
    loadLeeruitkomsten(onderdeelIds);
    loadCriteria(onderdeelIds);
    loadDimensies(onderdeelIds);
    loadLessen(onderdeelIds);
    loadToetsmomenten(onderdeelIds);
}

// Also the leeruitkomsten that a criterium of these onderdelen tests.
// A reused les or dimensie brings criteria along that test leeruitkomsten of another OWE.
void OWELoader::loadLeeruitkomsten(const std::string& onderdeelIds) {
    for (const auto& row : database_->execSqlSync(
             "SELECT onderdeel_id, gedeeld, nummer, omschrijving "
             "FROM leeruitkomst JOIN onderdeel USING (onderdeel_id) "
             "WHERE onderdeel_id = ANY(string_to_array($1, ',')::uuid[]) OR onderdeel_id IN ("
             "SELECT leeruitkomst_id FROM criterium_leeruitkomst "
             "JOIN beoordelingscriterium USING (criterium_id) "
             "LEFT JOIN les_criterium USING (criterium_id) "
             "LEFT JOIN toetsmoment_criterium USING (criterium_id) "
             "WHERE dimensie_id = ANY(string_to_array($1, ',')::uuid[]) "
             "OR les_id = ANY(string_to_array($1, ',')::uuid[]) "
             "OR toetsmoment_id = ANY(string_to_array($1, ',')::uuid[]))",
             onderdeelIds)) {
        leeruitkomsten_[text(row, "onderdeel_id")] = std::make_shared<domein::Leeruitkomst>(
            onderdeelData(row), row.at("nummer").as<int>(), text(row, "omschrijving"));
    }
}

void OWELoader::loadCriteria(const std::string& onderdeelIds) {
    const auto rows = database_->execSqlSync(
        "SELECT DISTINCT criterium_id, code, naam, weging, minimumscore, uitleg "
        "FROM beoordelingscriterium "
        "LEFT JOIN les_criterium USING (criterium_id) "
        "LEFT JOIN toetsmoment_criterium USING (criterium_id) "
        "WHERE dimensie_id = ANY(string_to_array($1, ',')::uuid[]) "
        "OR les_id = ANY(string_to_array($1, ',')::uuid[]) "
        "OR toetsmoment_id = ANY(string_to_array($1, ',')::uuid[])",
        onderdeelIds);
    std::vector<std::string> criteriumIds;
    for (const auto& row : rows) {
        criteriumIds.push_back(text(row, "criterium_id"));
    }
    const std::string list = asList(criteriumIds);

    PerOwner<domein::Niveau> niveaus;
    for (const auto& row : database_->execSqlSync(
             "SELECT criterium_id, score, beschrijving FROM niveau "
             "WHERE criterium_id = ANY(string_to_array($1, ',')::uuid[]) ORDER BY score",
             list)) {
        niveaus[text(row, "criterium_id")].push_back(
            std::make_shared<domein::Niveau>(row.at("score").as<int>(), text(row, "beschrijving")));
    }
    PerOwner<domein::Leeruitkomst> tested;
    for (const auto& row :
         database_->execSqlSync("SELECT criterium_id, leeruitkomst_id FROM criterium_leeruitkomst "
                                "WHERE criterium_id = ANY(string_to_array($1, ',')::uuid[])",
                                list)) {
        tested[text(row, "criterium_id")].push_back(
            leeruitkomsten_.at(text(row, "leeruitkomst_id")));
    }
    for (const auto& row : rows) {
        const std::string criteriumId = text(row, "criterium_id");
        criteria_[criteriumId] =
            std::make_shared<domein::Beoordelingscriterium>(domein::CriteriumData{
                .id = criteriumId,
                .code = text(row, "code"),
                .naam = text(row, "naam"),
                .weging = row.at("weging").as<int>(),
                .minimumscore = row.at("minimumscore").as<int>(),
                .uitleg = text(row, "uitleg"),
                .niveaus = niveaus[criteriumId],
                .leeruitkomsten = tested[criteriumId],
            });
    }
}

void OWELoader::loadDimensies(const std::string& onderdeelIds) {
    PerOwner<domein::Beoordelingscriterium> criteria;
    for (const auto& row : database_->execSqlSync(
             "SELECT dimensie_id, criterium_id FROM beoordelingscriterium "
             "WHERE dimensie_id = ANY(string_to_array($1, ',')::uuid[]) ORDER BY code",
             onderdeelIds)) {
        criteria[text(row, "dimensie_id")].push_back(criteria_.at(text(row, "criterium_id")));
    }
    for (const auto& row :
         database_->execSqlSync("SELECT onderdeel_id, gedeeld, naam "
                                "FROM beoordelingsdimensie JOIN onderdeel USING (onderdeel_id) "
                                "WHERE onderdeel_id = ANY(string_to_array($1, ',')::uuid[])",
                                onderdeelIds)) {
        const std::string onderdeelId = text(row, "onderdeel_id");
        dimensies_[onderdeelId] = std::make_shared<domein::Beoordelingsdimensie>(
            onderdeelData(row), text(row, "naam"), criteria[onderdeelId]);
    }
}

void OWELoader::loadLessen(const std::string& onderdeelIds) {
    PerOwner<domein::Beoordelingscriterium> criteria;
    for (const auto& row : database_->execSqlSync(
             "SELECT les_id, criterium_id "
             "FROM les_criterium JOIN beoordelingscriterium USING (criterium_id) "
             "WHERE les_id = ANY(string_to_array($1, ',')::uuid[]) ORDER BY code",
             onderdeelIds)) {
        criteria[text(row, "les_id")].push_back(criteria_.at(text(row, "criterium_id")));
    }
    for (const auto& row :
         database_->execSqlSync("SELECT onderdeel_id, gedeeld, naam, onderwijsweek, beschrijving "
                                "FROM les JOIN onderdeel USING (onderdeel_id) "
                                "WHERE onderdeel_id = ANY(string_to_array($1, ',')::uuid[])",
                                onderdeelIds)) {
        const std::string onderdeelId = text(row, "onderdeel_id");
        lessen_[onderdeelId] = std::make_shared<domein::Les>(
            onderdeelData(row), text(row, "naam"), row.at("onderwijsweek").as<int>(),
            text(row, "beschrijving"), criteria[onderdeelId]);
    }
}

void OWELoader::loadToetsmomenten(const std::string& onderdeelIds) {
    PerOwner<domein::Beoordelingscriterium> criteria;
    for (const auto& row : database_->execSqlSync(
             "SELECT toetsmoment_id, criterium_id "
             "FROM toetsmoment_criterium JOIN beoordelingscriterium USING (criterium_id) "
             "WHERE toetsmoment_id = ANY(string_to_array($1, ',')::uuid[]) ORDER BY code",
             onderdeelIds)) {
        criteria[text(row, "toetsmoment_id")].push_back(criteria_.at(text(row, "criterium_id")));
    }
    for (const auto& row : database_->execSqlSync(
             "SELECT onderdeel_id, gedeeld, naam, soort, startweek, deadlineweek "
             "FROM toetsmoment JOIN onderdeel USING (onderdeel_id) "
             "WHERE onderdeel_id = ANY(string_to_array($1, ',')::uuid[])",
             onderdeelIds)) {
        const std::string onderdeelId = text(row, "onderdeel_id");
        const auto soort = text(row, "soort") == "TOETS" ? domein::SoortToetsmoment::TOETS
                                                         : domein::SoortToetsmoment::OPDRACHT;
        toetsmomenten_[onderdeelId] = std::make_shared<domein::Toetsmoment>(
            onderdeelData(row), text(row, "naam"), soort, row.at("startweek").as<int>(),
            row.at("deadlineweek").as<int>(), criteria[onderdeelId]);
    }
}

} // namespace icde::datalaag
