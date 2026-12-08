#include "Rubric.hpp"

#include <algorithm>
#include <cstddef>
#include <map>
#include <memory>
#include <string>
#include <vector>

#include "Beoordelingscriterium.hpp"
#include "Beoordelingsdimensie.hpp"
#include "Leeruitkomst.hpp"
#include "OWEOnderdeel.hpp"

namespace icde::domein {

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

void Rubric::hergebruik(const std::shared_ptr<Beoordelingsdimensie>& /*dimensie*/) {}

bool Rubric::verwijder(const OWEOnderdeel& onderdeel) {
    const auto match = [&onderdeel](const auto& item) { return item.get() == &onderdeel; };
    std::size_t verwijderd = 0;
    verwijderd += std::erase_if(dimensies_, match);
    verwijderd += std::erase_if(hergebruikt_, match);
    return verwijderd != 0;
}

bool Rubric::bevat(const OWEOnderdeel& onderdeel) const {
    const auto match = [&onderdeel](const auto& item) { return item.get() == &onderdeel; };
    return std::ranges::any_of(dimensies_, match) || std::ranges::any_of(hergebruikt_, match);
}

// Unfinished instance operation from the class diagram.
// NOLINTNEXTLINE(readability-convert-member-functions-to-static)
std::shared_ptr<OWEOnderdeel> Rubric::zoekOnderdeel(const std::string& /*onderdeelId*/) const {
    return {};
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

// Unfinished instance operation from the class diagram.
// NOLINTNEXTLINE(readability-convert-member-functions-to-static)
std::vector<std::shared_ptr<Beoordelingscriterium>> Rubric::geefCriteria() const {
    return {};
}

} // namespace icde::domein
