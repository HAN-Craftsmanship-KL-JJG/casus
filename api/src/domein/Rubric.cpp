#include "Rubric.hpp"

#include <map>
#include <memory>
#include <string>
#include <vector>

#include "Beoordelingscriterium.hpp"
#include "Beoordelingsdimensie.hpp"
#include "Leeruitkomst.hpp"
#include "OWEOnderdeel.hpp"

namespace icde::domein {

// Instance operation from the class diagram.
// Remove this guard when its use case adds stateful behavior.
// NOLINTBEGIN(readability-convert-member-functions-to-static)
std::shared_ptr<Beoordelingsdimensie>
Rubric::toevoegenDimensie(const std::string& /*naam*/, const std::string& /*criteriumCode*/,
                          const std::string& /*criteriumNaam*/, int /*weging*/,
                          int /*minimumscore*/, const std::string& /*uitleg*/,
                          const std::map<int, std::string>& /*niveaus*/,
                          const std::vector<std::shared_ptr<Leeruitkomst>>& /*leeruitkomsten*/) {
    return {};
}
// NOLINTEND(readability-convert-member-functions-to-static)

void Rubric::hergebruik(const std::shared_ptr<Beoordelingsdimensie>& /*dimensie*/) {}

// Instance operation from the class diagram.
// Remove this guard when its use case adds stateful behavior.
// NOLINTBEGIN(readability-convert-member-functions-to-static)
bool Rubric::verwijder(const OWEOnderdeel& /*onderdeel*/) {
    return {};
}
// NOLINTEND(readability-convert-member-functions-to-static)

// Instance operation from the class diagram.
// Remove this guard when its use case adds stateful behavior.
// NOLINTBEGIN(readability-convert-member-functions-to-static)
bool Rubric::bevat(const OWEOnderdeel& /*onderdeel*/) const {
    return {};
}
// NOLINTEND(readability-convert-member-functions-to-static)

// Instance operation from the class diagram.
// Remove this guard when its use case adds stateful behavior.
// NOLINTBEGIN(readability-convert-member-functions-to-static)
std::shared_ptr<OWEOnderdeel> Rubric::zoekOnderdeel(const std::string& /*onderdeelId*/) const {
    return {};
}
// NOLINTEND(readability-convert-member-functions-to-static)

// Instance operation from the class diagram.
// Remove this guard when its use case adds stateful behavior.
// NOLINTBEGIN(readability-convert-member-functions-to-static)
std::shared_ptr<Beoordelingsdimensie> Rubric::zoekDimensie(const std::string& /*naam*/) const {
    return {};
}
// NOLINTEND(readability-convert-member-functions-to-static)

// Instance operation from the class diagram.
// Remove this guard when its use case adds stateful behavior.
// NOLINTBEGIN(readability-convert-member-functions-to-static)
std::vector<std::shared_ptr<Beoordelingscriterium>>
Rubric::zoekCriteria(const std::vector<std::string>& /*codes*/) const {
    return {};
}
// NOLINTEND(readability-convert-member-functions-to-static)

// Instance operation from the class diagram.
// Remove this guard when its use case adds stateful behavior.
// NOLINTBEGIN(readability-convert-member-functions-to-static)
std::vector<std::shared_ptr<Beoordelingscriterium>> Rubric::geefCriteria() const {
    return {};
}
// NOLINTEND(readability-convert-member-functions-to-static)

} // namespace icde::domein
