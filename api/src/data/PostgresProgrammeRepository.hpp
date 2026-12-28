// Pattern: Repository and Data Mapper, for programmes.

#ifndef API_DATA_POSTGRESPROGRAMMEREPOSITORY_HPP
#define API_DATA_POSTGRESPROGRAMMEREPOSITORY_HPP

#include <drogon/orm/DbClient.h>

#include <optional>
#include <string>
#include <vector>

#include "Programme.hpp"
#include "ProgrammeRepository.hpp"

namespace icde::data {

// The ProgrammeRepository that reads the table programme in PostgreSQL.
// CourseUnitLoader reads the course units of a programme.
// A query blocks until PostgreSQL answers (design choice A3).
class PostgresProgrammeRepository : public domain::ProgrammeRepository {
public:
    explicit PostgresProgrammeRepository(drogon::orm::DbClientPtr database);

    [[nodiscard]] std::optional<domain::Programme> find(
        const std::string& name
    ) const override;

    [[nodiscard]] std::vector<domain::Programme> findAll() const override;

private:
    drogon::orm::DbClientPtr database_;
};

} // namespace icde::data

#endif // API_DATA_POSTGRESPROGRAMMEREPOSITORY_HPP
