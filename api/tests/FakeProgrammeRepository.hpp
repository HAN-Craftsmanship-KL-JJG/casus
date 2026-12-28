// Pattern: Service Stub, takes the place of a Repository.

#ifndef API_TESTS_FAKEPROGRAMMEREPOSITORY_HPP
#define API_TESTS_FAKEPROGRAMMEREPOSITORY_HPP

#include <algorithm>
#include <optional>
#include <string>
#include <utility>
#include <vector>

#include "Programme.hpp"
#include "ProgrammeRepository.hpp"

namespace icde::tests {

// A ProgrammeRepository in memory, so a unit test needs no database.
class FakeProgrammeRepository : public domain::ProgrammeRepository {
public:
    explicit FakeProgrammeRepository(std::vector<domain::Programme> programmes)
        : programmes_(std::move(programmes)) {}

    [[nodiscard]] std::optional<domain::Programme> find(
        const std::string& name
    ) const override {
        const auto found = std::ranges::find_if(
            programmes_,
            [&name](const domain::Programme& programme) {
                return programme.name() == name;
            }
        );
        if (found == programmes_.end()) {
            return std::nullopt;
        }
        return *found;
    }

    [[nodiscard]] std::vector<domain::Programme> findAll() const override {
        return programmes_;
    }

private:
    std::vector<domain::Programme> programmes_;
};

} // namespace icde::tests

#endif // API_TESTS_FAKEPROGRAMMEREPOSITORY_HPP
