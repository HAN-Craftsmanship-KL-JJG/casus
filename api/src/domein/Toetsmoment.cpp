#include "Toetsmoment.hpp"

#include <memory>

#include "Beoordelingscriterium.hpp"
#include "OWE.hpp"
#include "OWEOnderdeel.hpp"
#include "Planning.hpp"

namespace icde::domein {

std::shared_ptr<OWEOnderdeel> Toetsmoment::kopieerNaar(Planning& /*planning*/) {
    return {};
}

void Toetsmoment::hergebruikIn(OWE& /*owe*/) {}

// Instance operation from the class diagram.
// Remove this guard when its use case adds stateful behavior.
// NOLINTBEGIN(readability-convert-member-functions-to-static)
bool Toetsmoment::beoordeelt(const Beoordelingscriterium& /*criterium*/) const {
    return {};
}
// NOLINTEND(readability-convert-member-functions-to-static)

// Instance operation from the class diagram.
// Remove this guard when its use case adds stateful behavior.
// NOLINTBEGIN(readability-convert-member-functions-to-static)
bool Toetsmoment::omvat(int /*week*/) const {
    return {};
}
// NOLINTEND(readability-convert-member-functions-to-static)

} // namespace icde::domein
