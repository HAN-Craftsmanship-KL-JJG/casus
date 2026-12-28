#ifndef API_DATALAAG_POSTGRESOWEREPOSITORY_HPP
#define API_DATALAAG_POSTGRESOWEREPOSITORY_HPP

#include <drogon/orm/DbClient.h>

#include <memory>
#include <string>
#include <vector>

#include "EVL.hpp"
#include "OWE.hpp"
#include "OWEOnderdeel.hpp"
#include "OWERepository.hpp"

namespace icde::datalaag {

// The OWERepository that stores OWEs in PostgreSQL. OWELoader reads them.
// A query blocks until PostgreSQL answers (design choice A3).
class PostgresOWERepository : public domein::OWERepository {
public:
    explicit PostgresOWERepository(drogon::orm::DbClientPtr database);

    [[nodiscard]] std::shared_ptr<domein::OWE> zoek(const std::string& code) const override;
    [[nodiscard]] std::vector<std::shared_ptr<domein::OWE>> zoekAlle() const override;
    [[nodiscard]] std::vector<std::shared_ptr<domein::OWEOnderdeel>>
    zoekGedeeldeOnderdelen() const override;
    [[nodiscard]] std::shared_ptr<domein::OWEOnderdeel>
    zoekGedeeldOnderdeel(const std::string& onderdeelId) const override;
    [[nodiscard]] bool wordtHergebruikt(const std::string& onderdeelId) const override;
    void bewaar(const domein::OWE& owe) override;
    [[nodiscard]] bool wijzigVeld(const std::string& objectId, const std::string& veld,
                                  const std::string& oudeWaarde,
                                  const std::string& nieuweWaarde) override;
    void verwijder(const domein::OWE& owe) override;
    void verwijderEVL(const domein::EVL& evl) override;

private:
    drogon::orm::DbClientPtr database_;
};

} // namespace icde::datalaag

#endif // API_DATALAAG_POSTGRESOWEREPOSITORY_HPP
