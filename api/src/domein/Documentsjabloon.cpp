#include "Documentsjabloon.hpp"

#include <string>
#include <vector>

#include "OWE.hpp"

namespace icde::domein {

// Instance operation from the class diagram.
// Remove this guard when its use case adds stateful behavior.
// NOLINTBEGIN(readability-convert-member-functions-to-static)
std::vector<std::string>
Documentsjabloon::zoekOntbrekendeGegevens(const OWE& /*owe*/,
                                          const std::vector<std::string>& /*onderdelen*/) const {
    return {};
}
// NOLINTEND(readability-convert-member-functions-to-static)

// Instance operation from the class diagram.
// Remove this guard when its use case adds stateful behavior.
// NOLINTBEGIN(readability-convert-member-functions-to-static)
std::string Documentsjabloon::maakInhoud(const OWE& /*owe*/,
                                         const std::vector<std::string>& /*onderdelen*/) const {
    return {};
}
// NOLINTEND(readability-convert-member-functions-to-static)

} // namespace icde::domein
