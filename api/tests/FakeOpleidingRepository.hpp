#ifndef API_TESTS_FAKEOPLEIDINGREPOSITORY_HPP
#define API_TESTS_FAKEOPLEIDINGREPOSITORY_HPP

#include <algorithm>
#include <optional>
#include <string>
#include <utility>
#include <vector>

#include "Opleiding.hpp"
#include "OpleidingRepository.hpp"

namespace icde::tests {

// An OpleidingRepository in memory, so a unit test needs no database.
class FakeOpleidingRepository : public domein::OpleidingRepository {
public:
    explicit FakeOpleidingRepository(std::vector<domein::Opleiding> opleidingen)
        : opleidingen_(std::move(opleidingen)) {}

    [[nodiscard]] std::optional<domein::Opleiding> zoek(const std::string& naam) const override {
        const auto gevonden =
            std::ranges::find_if(opleidingen_, [&naam](const domein::Opleiding& opleiding) {
                return opleiding.naam() == naam;
            });
        if (gevonden == opleidingen_.end()) {
            return std::nullopt;
        }
        return *gevonden;
    }

    [[nodiscard]] std::vector<domein::Opleiding> zoekAlle() const override {
        return opleidingen_;
    }

private:
    std::vector<domein::Opleiding> opleidingen_;
};

} // namespace icde::tests

#endif // API_TESTS_FAKEOPLEIDINGREPOSITORY_HPP
