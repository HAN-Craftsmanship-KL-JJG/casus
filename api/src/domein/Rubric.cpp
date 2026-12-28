#include "Rubric.hpp"

#include <algorithm>
#include <cstddef>
#include <map>
#include <memory>
#include <string>
#include <utility>
#include <vector>

#include "Beoordelingscriterium.hpp"
#include "Beoordelingsdimensie.hpp"
#include "Leeruitkomst.hpp"
#include "OWEOnderdeel.hpp"

namespace icde::domein {

Rubric::Rubric(std::vector<std::shared_ptr<Beoordelingsdimensie>> dimensies,
               std::vector<std::shared_ptr<Beoordelingsdimensie>> hergebruikt)
    : dimensies_(std::move(dimensies)), hergebruikt_(std::move(hergebruikt)) {}

// Unfinished instance operation from the class diagram.
std::shared_ptr<Beoordelingsdimensie>
// NOLINTNEXTLINE(readability-convert-member-functions-to-static)
Rubric::toevoegenDimensie(const std::string& /*naam*/, const std::string& /*criteriumCode*/,
                          const std::string& /*criteriumNaam*/, int /*weging*/,
                          int /*minimumscore*/, const std::string& /*uitleg*/,
                          const std::map<int, std::string>& /*niveaus*/,
                          const std::vector<std::shared_ptr<Leeruitkomst>>& /*leeruitkomsten*/) {
    return {};
}

void Rubric::hergebruik(const std::shared_ptr<Beoordelingsdimensie>& dimensie) {
    hergebruikt_.push_back(dimensie);
}

bool Rubric::verwijder(const OWEOnderdeel& onderdeel) {
    const auto match = [&onderdeel](const auto& item) { return item->isSameAs(onderdeel); };
    std::size_t deleted = 0;
    deleted += std::erase_if(dimensies_, match);
    deleted += std::erase_if(hergebruikt_, match);
    return deleted != 0;
}

bool Rubric::bevat(const OWEOnderdeel& onderdeel) const {
    const auto match = [&onderdeel](const auto& item) { return item->isSameAs(onderdeel); };
    return std::ranges::any_of(dimensies_, match) || std::ranges::any_of(hergebruikt_, match);
}

std::shared_ptr<OWEOnderdeel> Rubric::zoekOnderdeel(const std::string& onderdeelId) const {
    for (const auto& dimensie : listDimensies()) {
        if (dimensie->id() == onderdeelId) {
            return dimensie;
        }
    }
    return nullptr;
}

// Unfinished instance operation from the class diagram.
// NOLINTNEXTLINE(readability-convert-member-functions-to-static)
std::shared_ptr<Beoordelingsdimensie> Rubric::zoekDimensie(const std::string& /*naam*/) const {
    return {};
}

// Unfinished instance operation from the class diagram.
std::vector<std::shared_ptr<Beoordelingscriterium>>
// NOLINTNEXTLINE(readability-convert-member-functions-to-static)
Rubric::zoekCriteria(const std::vector<std::string>& /*codes*/) const {
    return {};
}

std::vector<std::shared_ptr<Beoordelingscriterium>> Rubric::geefCriteria() const {
    std::vector<std::shared_ptr<Beoordelingscriterium>> criteria;
    for (const auto& dimensie : listDimensies()) {
        criteria.insert(criteria.end(), dimensie->criteria().begin(), dimensie->criteria().end());
    }
    return criteria;
}

std::vector<std::shared_ptr<Beoordelingsdimensie>> Rubric::listDimensies() const {
    auto all = dimensies_;
    all.insert(all.end(), hergebruikt_.begin(), hergebruikt_.end());
    return all;
}

const std::vector<std::shared_ptr<Beoordelingsdimensie>>& Rubric::ownDimensies() const {
    return dimensies_;
}

const std::vector<std::shared_ptr<Beoordelingsdimensie>>& Rubric::reusedDimensies() const {
    return hergebruikt_;
}

} // namespace icde::domein
