#ifndef API_DATALAAG_OWELOADER_HPP
#define API_DATALAAG_OWELOADER_HPP

#include <drogon/orm/DbClient.h>
#include <drogon/orm/Result.h>

#include <map>
#include <memory>
#include <string>
#include <vector>

#include "Beoordelingscriterium.hpp"
#include "Beoordelingsdimensie.hpp"
#include "Leeruitkomst.hpp"
#include "Les.hpp"
#include "OWE.hpp"
#include "OWEOnderdeel.hpp"
#include "Toetsmoment.hpp"

namespace icde::datalaag {

// Turns rows into OWEs with all their onderdelen (Data Mapper).
// A class of its own, so PostgresOWERepository stays short (Single Responsibility Principle).
//
// It loads all rows of one kind with one query, not one query per onderdeel.
// So the number of queries stays the same when an OWE grows.
//
// Use a new OWELoader for each question: it remembers the objects it made, so an onderdeel that two
// OWEs use is one object. It does not remember them for longer, because then the user would see old
// data (BR6).
class OWELoader {
public:
    explicit OWELoader(drogon::orm::DbClient& database);

    // The rows need the columns of the table owe.
    [[nodiscard]] std::vector<std::shared_ptr<domein::OWE>>
    loadOWEs(const drogon::orm::Result& rows);
    [[nodiscard]] std::vector<std::shared_ptr<domein::OWEOnderdeel>>
    loadOnderdelen(const std::vector<std::string>& onderdeelIds);

private:
    drogon::orm::DbClient* database_;
    std::map<std::string, std::shared_ptr<domein::Leeruitkomst>> leeruitkomsten_;
    std::map<std::string, std::shared_ptr<domein::Beoordelingscriterium>> criteria_;
    std::map<std::string, std::shared_ptr<domein::Beoordelingsdimensie>> dimensies_;
    std::map<std::string, std::shared_ptr<domein::Les>> lessen_;
    std::map<std::string, std::shared_ptr<domein::Toetsmoment>> toetsmomenten_;

    void loadAll(const std::string& onderdeelIds);
    void loadLeeruitkomsten(const std::string& onderdeelIds);
    void loadCriteria(const std::string& onderdeelIds);
    void loadDimensies(const std::string& onderdeelIds);
    void loadLessen(const std::string& onderdeelIds);
    void loadToetsmomenten(const std::string& onderdeelIds);
};

} // namespace icde::datalaag

#endif // API_DATALAAG_OWELOADER_HPP
