#include "Planning.hpp"

#include <memory>
#include <string>
#include <vector>

#include "Beoordelingscriterium.hpp"
#include "Les.hpp"
#include "OWEOnderdeel.hpp"
#include "SoortToetsmoment.hpp"
#include "Toetsmoment.hpp"

namespace icde::domein {

// Instance operation from the class diagram.
// Remove this guard when its use case adds stateful behavior.
// NOLINTBEGIN(readability-convert-member-functions-to-static)
std::shared_ptr<Les>
Planning::toevoegenLes(const std::string& /*naam*/, int /*onderwijsweek*/,
                       const std::string& /*beschrijving*/,
                       const std::vector<std::shared_ptr<Beoordelingscriterium>>& /*criteria*/) {
    return {};
}
// NOLINTEND(readability-convert-member-functions-to-static)

// Instance operation from the class diagram.
// Remove this guard when its use case adds stateful behavior.
// NOLINTBEGIN(readability-convert-member-functions-to-static)
std::shared_ptr<Toetsmoment> Planning::toevoegenToetsmoment(
    const std::string& /*naam*/, SoortToetsmoment /*soort*/, int /*startweek*/,
    int /*deadlineweek*/, const std::vector<std::shared_ptr<Beoordelingscriterium>>& /*criteria*/) {
    return {};
}
// NOLINTEND(readability-convert-member-functions-to-static)

void Planning::hergebruik(const std::shared_ptr<Les>& /*les*/) {}

void Planning::hergebruik(const std::shared_ptr<Toetsmoment>& /*toetsmoment*/) {}

// Instance operation from the class diagram.
// Remove this guard when its use case adds stateful behavior.
// NOLINTBEGIN(readability-convert-member-functions-to-static)
bool Planning::verwijder(const OWEOnderdeel& /*onderdeel*/) {
    return {};
}
// NOLINTEND(readability-convert-member-functions-to-static)

// Instance operation from the class diagram.
// Remove this guard when its use case adds stateful behavior.
// NOLINTBEGIN(readability-convert-member-functions-to-static)
bool Planning::bevat(const OWEOnderdeel& /*onderdeel*/) const {
    return {};
}
// NOLINTEND(readability-convert-member-functions-to-static)

// Instance operation from the class diagram.
// Remove this guard when its use case adds stateful behavior.
// NOLINTBEGIN(readability-convert-member-functions-to-static)
std::shared_ptr<OWEOnderdeel> Planning::zoekOnderdeel(const std::string& /*onderdeelId*/) const {
    return {};
}
// NOLINTEND(readability-convert-member-functions-to-static)

// Instance operation from the class diagram.
// Remove this guard when its use case adds stateful behavior.
// NOLINTBEGIN(readability-convert-member-functions-to-static)
std::vector<std::shared_ptr<Les>> Planning::geefLessen() const {
    return {};
}
// NOLINTEND(readability-convert-member-functions-to-static)

// Instance operation from the class diagram.
// Remove this guard when its use case adds stateful behavior.
// NOLINTBEGIN(readability-convert-member-functions-to-static)
std::vector<std::shared_ptr<Toetsmoment>> Planning::geefToetsmomenten() const {
    return {};
}
// NOLINTEND(readability-convert-member-functions-to-static)

void Planning::controleerWeek(int /*week*/) {}

} // namespace icde::domein
