#ifndef API_DATALAAG_POSTGRESOPLEIDINGREPOSITORY_HPP
#define API_DATALAAG_POSTGRESOPLEIDINGREPOSITORY_HPP

#include <drogon/orm/DbClient.h>

#include <optional>
#include <string>
#include <vector>

#include "Opleiding.hpp"
#include "OpleidingRepository.hpp"

namespace icde::datalaag {

// The OpleidingRepository that reads the table opleiding in PostgreSQL.
// A query blocks until PostgreSQL answers (design choice A3).
class PostgresOpleidingRepository : public domein::OpleidingRepository {
public:
    explicit PostgresOpleidingRepository(drogon::orm::DbClientPtr database);

    [[nodiscard]] std::optional<domein::Opleiding> zoek(const std::string& naam) const override;
    [[nodiscard]] std::vector<domein::Opleiding> zoekAlle() const override;

private:
    drogon::orm::DbClientPtr database_;
};

} // namespace icde::datalaag

#endif // API_DATALAAG_POSTGRESOPLEIDINGREPOSITORY_HPP
