#include "OWE.hpp"

#include <memory>
#include <string>
#include <vector>

#include "Dekking.hpp"
#include "EVL.hpp"
#include "Leeruitkomst.hpp"
#include "OWEOnderdeel.hpp"

namespace icde::domein {

// Unfinished instance operation from the class diagram.
// NOLINTNEXTLINE(readability-convert-member-functions-to-static)
std::shared_ptr<EVL> OWE::toevoegenEVL(const std::string& /*naam*/, int /*studiepunten*/) {
    return {};
}

void OWE::verwijderEVL(const std::string& /*naam*/) {}

// Unfinished instance operation from the class diagram.
// NOLINTNEXTLINE(readability-convert-member-functions-to-static)
std::shared_ptr<Leeruitkomst> OWE::toevoegenLeeruitkomst(const std::string& /*evlNaam*/,
                                                         int /*nummer*/,
                                                         const std::string& /*omschrijving*/) {
    return {};
}

void OWE::hergebruik(const std::shared_ptr<Leeruitkomst>& /*leeruitkomst*/) {}

void OWE::verwijder(const OWEOnderdeel& /*onderdeel*/) {}

// Unfinished instance operation from the class diagram.
// NOLINTNEXTLINE(readability-convert-member-functions-to-static)
bool OWE::bevat(const OWEOnderdeel& /*onderdeel*/) const {
    return {};
}

// Unfinished instance operation from the class diagram.
// NOLINTNEXTLINE(readability-convert-member-functions-to-static)
std::shared_ptr<OWEOnderdeel> OWE::zoekOnderdeel(const std::string& /*onderdeelId*/) const {
    return {};
}

// Unfinished instance operation from the class diagram.
std::vector<std::shared_ptr<Leeruitkomst>>
// NOLINTNEXTLINE(readability-convert-member-functions-to-static)
OWE::zoekLeeruitkomsten(const std::vector<int>& /*nummers*/) const {
    return {};
}

// Unfinished instance operation from the class diagram.
// NOLINTNEXTLINE(readability-convert-member-functions-to-static)
std::vector<std::shared_ptr<Leeruitkomst>> OWE::geefLeeruitkomsten() const {
    return {};
}

// Unfinished instance operation from the class diagram.
// NOLINTNEXTLINE(readability-convert-member-functions-to-static)
std::vector<Dekking> OWE::bepaalDekking() const {
    return {};
}

} // namespace icde::domein
