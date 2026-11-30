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

// Instance operation from the class diagram.
// Remove this guard when its use case adds stateful behavior.
// NOLINTBEGIN(readability-convert-member-functions-to-static)
std::shared_ptr<Beoordelingscriterium> Beoordelingsdimensie::toevoegenCriterium(
    const std::string& /*code*/, const std::string& /*naam*/, int /*weging*/, int /*minimumscore*/,
    const std::string& /*uitleg*/, const std::map<int, std::string>& /*niveaus*/,
    const std::vector<std::shared_ptr<Leeruitkomst>>& /*leeruitkomsten*/) {
    return {};
}
// NOLINTEND(readability-convert-member-functions-to-static)

void Beoordelingsdimensie::verwijderCriterium(const std::string& /*code*/) {}

} // namespace icde::domein
