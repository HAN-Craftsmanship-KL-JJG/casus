#include "Beoordelingsdimensie.hpp"

#include <map>
#include <memory>
#include <string>
#include <vector>

#include "Beoordelingscriterium.hpp"
#include "Leeruitkomst.hpp"
#include "OWE.hpp"

namespace icde::domein {

void Beoordelingsdimensie::hergebruikIn(OWE& /*owe*/) {}

// Unfinished instance operation from the class diagram.
// NOLINTNEXTLINE(readability-convert-member-functions-to-static)
std::shared_ptr<Beoordelingscriterium> Beoordelingsdimensie::toevoegenCriterium(
    const std::string& /*code*/, const std::string& /*naam*/, int /*weging*/, int /*minimumscore*/,
    const std::string& /*uitleg*/, const std::map<int, std::string>& /*niveaus*/,
    const std::vector<std::shared_ptr<Leeruitkomst>>& /*leeruitkomsten*/) {
    return {};
}

void Beoordelingsdimensie::verwijderCriterium(const std::string& /*code*/) {}

} // namespace icde::domein
