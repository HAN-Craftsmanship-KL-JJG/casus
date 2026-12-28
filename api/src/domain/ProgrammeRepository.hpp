// Pattern: Repository and Separated Interface: the data layer implements it
// (K2).

#ifndef API_DOMAIN_PROGRAMMEREPOSITORY_HPP
#define API_DOMAIN_PROGRAMMEREPOSITORY_HPP

#include <optional>
#include <string>
#include <vector>

#include "Programme.hpp"

namespace icde::domain {

// The domain owns this interface, and the data layer implements it.
// So the data layer depends on the domain, not the other way round.
class ProgrammeRepository {
public:
    // An interface is never copied or moved, only used through a reference.
    ProgrammeRepository() = default;
    ProgrammeRepository(const ProgrammeRepository&) = delete;
    ProgrammeRepository& operator=(const ProgrammeRepository&) = delete;
    ProgrammeRepository(ProgrammeRepository&&) = delete;
    ProgrammeRepository& operator=(ProgrammeRepository&&) = delete;
    virtual ~ProgrammeRepository() = default;

    // The programme with its course units.
    // Empty when no programme has this name.
    [[nodiscard]] virtual std::optional<Programme> find(
        const std::string& name
    ) const = 0;

    // All programmes, sorted by name, without their course units.
    // The user only chooses a name from this list, and loading every course
    // unit for that is slow. Use find for the coverage.
    [[nodiscard]] virtual std::vector<Programme> findAll() const = 0;
};

} // namespace icde::domain

#endif // API_DOMAIN_PROGRAMMEREPOSITORY_HPP
