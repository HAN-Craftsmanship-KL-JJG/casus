#ifndef API_TESTS_FAKEOWEREPOSITORY_HPP
#define API_TESTS_FAKEOWEREPOSITORY_HPP

#include <algorithm>
#include <iterator>
#include <memory>
#include <string>
#include <utility>
#include <vector>

#include "EVL.hpp"
#include "OWE.hpp"
#include "OWEOnderdeel.hpp"
#include "OWERepository.hpp"

namespace icde::tests {

// An OWERepository in memory, so a unit test needs no database.
// It records the calls that change something, so a test can check them.
class FakeOWERepository : public domein::OWERepository {
public:
    explicit FakeOWERepository(std::vector<std::shared_ptr<domein::OWE>> owes)
        : owes_(std::move(owes)) {}

    [[nodiscard]] std::shared_ptr<domein::OWE> zoek(const std::string& code) const override {
        const auto found =
            std::ranges::find_if(owes_, [&code](const auto& owe) { return owe->code() == code; });
        return found == owes_.end() ? nullptr : *found;
    }

    [[nodiscard]] std::vector<std::shared_ptr<domein::OWE>> zoekAlle() const override {
        return owes_;
    }

    [[nodiscard]] std::vector<std::shared_ptr<domein::OWEOnderdeel>>
    zoekGedeeldeOnderdelen() const override {
        std::vector<std::shared_ptr<domein::OWEOnderdeel>> gedeeld;
        for (const auto& owe : owes_) {
            std::ranges::copy_if(owe->listOwnOnderdelen(), std::back_inserter(gedeeld),
                                 [](const auto& onderdeel) { return onderdeel->isShared(); });
        }
        return gedeeld;
    }

    [[nodiscard]] std::shared_ptr<domein::OWEOnderdeel>
    zoekGedeeldOnderdeel(const std::string& onderdeelId) const override {
        for (const auto& onderdeel : zoekGedeeldeOnderdelen()) {
            if (onderdeel->id() == onderdeelId) {
                return onderdeel;
            }
        }
        return nullptr;
    }

    [[nodiscard]] bool wordtHergebruikt(const std::string& onderdeelId) const override {
        return std::ranges::any_of(owes_, [&onderdeelId](const auto& owe) {
            return std::ranges::any_of(
                owe->listReusedOnderdelen(),
                [&onderdeelId](const auto& item) { return item->id() == onderdeelId; });
        });
    }

    void bewaar(const domein::OWE& owe) override {
        stored_.push_back(owe.code());
    }

    [[nodiscard]] bool wijzigVeld(const std::string& objectId, const std::string& veld,
                                  const std::string& oudeWaarde,
                                  const std::string& nieuweWaarde) override {
        changes_.push_back(objectId + " " + veld + " " + oudeWaarde + " " + nieuweWaarde);
        return wijzigVeldWorks_;
    }

    void verwijder(const domein::OWE& owe) override {
        deleted_.push_back(owe.code());
    }

    void verwijderEVL(const domein::EVL& evl) override {
        deleted_.push_back(evl.naam());
    }

    // Plays another user who changes each field first (K8).
    void makeWijzigVeldFail() {
        wijzigVeldWorks_ = false;
    }

    [[nodiscard]] const std::vector<std::string>& stored() const {
        return stored_;
    }
    [[nodiscard]] const std::vector<std::string>& changes() const {
        return changes_;
    }
    [[nodiscard]] const std::vector<std::string>& deleted() const {
        return deleted_;
    }

private:
    bool wijzigVeldWorks_{true};
    std::vector<std::string> stored_;
    std::vector<std::string> changes_;
    std::vector<std::string> deleted_;
    std::vector<std::shared_ptr<domein::OWE>> owes_;
};

} // namespace icde::tests

#endif // API_TESTS_FAKEOWEREPOSITORY_HPP
