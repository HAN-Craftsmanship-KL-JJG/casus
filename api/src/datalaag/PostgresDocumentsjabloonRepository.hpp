#ifndef API_DATALAAG_POSTGRESDOCUMENTSJABLOONREPOSITORY_HPP
#define API_DATALAAG_POSTGRESDOCUMENTSJABLOONREPOSITORY_HPP

#include <drogon/orm/DbClient.h>

#include <memory>
#include <string>
#include <vector>

#include "Documentsjabloon.hpp"
#include "DocumentsjabloonRepository.hpp"

namespace icde::datalaag {

// The DocumentsjabloonRepository that uses the table documentsjabloon in PostgreSQL.
class PostgresDocumentsjabloonRepository : public domein::DocumentsjabloonRepository {
public:
    explicit PostgresDocumentsjabloonRepository(drogon::orm::DbClientPtr database);

    [[nodiscard]] std::shared_ptr<domein::Documentsjabloon>
    zoek(const std::string& naam) const override;
    [[nodiscard]] std::vector<std::shared_ptr<domein::Documentsjabloon>> zoekAlle() const override;
    void bewaar(const domein::Documentsjabloon& sjabloon) override;

private:
    drogon::orm::DbClientPtr database_;
};

} // namespace icde::datalaag

#endif // API_DATALAAG_POSTGRESDOCUMENTSJABLOONREPOSITORY_HPP
