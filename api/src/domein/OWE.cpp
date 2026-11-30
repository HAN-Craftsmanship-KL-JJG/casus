#include "OWE.hpp"

#include <memory>
#include <string>
#include <vector>

#include "Dekking.hpp"
#include "EVL.hpp"
#include "Leeruitkomst.hpp"
#include "OWEOnderdeel.hpp"

namespace icde::domein {

// Instance operation from the class diagram.
// Remove this guard when its use case adds stateful behavior.
// NOLINTBEGIN(readability-convert-member-functions-to-static)
std::shared_ptr<EVL> OWE::toevoegenEVL(const std::string& /*naam*/, int /*studiepunten*/) {
    return {};
}
// NOLINTEND(readability-convert-member-functions-to-static)

void OWE::verwijderEVL(const std::string& /*naam*/) {}

// Instance operation from the class diagram.
// Remove this guard when its use case adds stateful behavior.
// NOLINTBEGIN(readability-convert-member-functions-to-static)
std::shared_ptr<Leeruitkomst> OWE::toevoegenLeeruitkomst(const std::string& /*evlNaam*/,
                                                         int /*nummer*/,
                                                         const std::string& /*omschrijving*/) {
    return {};
}
// NOLINTEND(readability-convert-member-functions-to-static)

void OWE::hergebruik(const std::shared_ptr<Leeruitkomst>& /*leeruitkomst*/) {}

void OWE::verwijder(const OWEOnderdeel& /*onderdeel*/) {}

// Instance operation from the class diagram.
// Remove this guard when its use case adds stateful behavior.
// NOLINTBEGIN(readability-convert-member-functions-to-static)
bool OWE::bevat(const OWEOnderdeel& /*onderdeel*/) const {
    return {};
}
// NOLINTEND(readability-convert-member-functions-to-static)

// Instance operation from the class diagram.
// Remove this guard when its use case adds stateful behavior.
// NOLINTBEGIN(readability-convert-member-functions-to-static)
std::shared_ptr<OWEOnderdeel> OWE::zoekOnderdeel(const std::string& /*onderdeelId*/) const {
    return {};
}
// NOLINTEND(readability-convert-member-functions-to-static)

// Instance operation from the class diagram.
// Remove this guard when its use case adds stateful behavior.
// NOLINTBEGIN(readability-convert-member-functions-to-static)
std::vector<std::shared_ptr<Leeruitkomst>>
OWE::zoekLeeruitkomsten(const std::vector<int>& /*nummers*/) const {
    return {};
}
// NOLINTEND(readability-convert-member-functions-to-static)

// Instance operation from the class diagram.
// Remove this guard when its use case adds stateful behavior.
// NOLINTBEGIN(readability-convert-member-functions-to-static)
std::vector<std::shared_ptr<Leeruitkomst>> OWE::geefLeeruitkomsten() const {
    return {};
}
// NOLINTEND(readability-convert-member-functions-to-static)

// Instance operation from the class diagram.
// Remove this guard when its use case adds stateful behavior.
// NOLINTBEGIN(readability-convert-member-functions-to-static)
std::vector<Dekking> OWE::bepaalDekking() const {
    return {};
}
// NOLINTEND(readability-convert-member-functions-to-static)

} // namespace icde::domein
