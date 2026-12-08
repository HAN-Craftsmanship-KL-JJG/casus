#include "Planning.hpp"

#include <algorithm>
#include <cstddef>
#include <memory>
#include <string>
#include <vector>

#include "Beoordelingscriterium.hpp"
#include "Les.hpp"
#include "OWEOnderdeel.hpp"
#include "SoortToetsmoment.hpp"
#include "Toetsmoment.hpp"

namespace icde::domein {

// Unfinished instance operation from the class diagram.
std::shared_ptr<Les>
// NOLINTNEXTLINE(readability-convert-member-functions-to-static)
Planning::toevoegenLes(const std::string& /*naam*/, int /*onderwijsweek*/,
                       const std::string& /*beschrijving*/,
                       const std::vector<std::shared_ptr<Beoordelingscriterium>>& /*criteria*/) {
    return {};
}

// Unfinished instance operation from the class diagram.
// NOLINTNEXTLINE(readability-convert-member-functions-to-static)
std::shared_ptr<Toetsmoment> Planning::toevoegenToetsmoment(
    const std::string& /*naam*/, SoortToetsmoment /*soort*/, int /*startweek*/,
    int /*deadlineweek*/, const std::vector<std::shared_ptr<Beoordelingscriterium>>& /*criteria*/) {
    return {};
}

void Planning::hergebruik(const std::shared_ptr<Les>& /*les*/) {}

void Planning::hergebruik(const std::shared_ptr<Toetsmoment>& /*toetsmoment*/) {}

bool Planning::verwijder(const OWEOnderdeel& onderdeel) {
    const auto match = [&onderdeel](const auto& item) { return item.get() == &onderdeel; };
    std::size_t verwijderd = 0;
    verwijderd += std::erase_if(lessen_, match);
    verwijderd += std::erase_if(toetsmomenten_, match);
    verwijderd += std::erase_if(hergebruikteLessen_, match);
    verwijderd += std::erase_if(hergebruikteToetsmomenten_, match);
    return verwijderd != 0;
}

bool Planning::bevat(const OWEOnderdeel& onderdeel) const {
    const auto match = [&onderdeel](const auto& item) { return item.get() == &onderdeel; };
    return std::ranges::any_of(lessen_, match) || std::ranges::any_of(toetsmomenten_, match) ||
           std::ranges::any_of(hergebruikteLessen_, match) ||
           std::ranges::any_of(hergebruikteToetsmomenten_, match);
}

// Unfinished instance operation from the class diagram.
// NOLINTNEXTLINE(readability-convert-member-functions-to-static)
std::shared_ptr<OWEOnderdeel> Planning::zoekOnderdeel(const std::string& /*onderdeelId*/) const {
    return {};
}

std::vector<std::shared_ptr<Les>> Planning::geefLessen() const {
    return lessen_;
}

std::vector<std::shared_ptr<Toetsmoment>> Planning::geefToetsmomenten() const {
    return toetsmomenten_;
}

void Planning::controleerWeek(int /*week*/) {}

} // namespace icde::domein
