#include "Beoordelingscriterium.hpp"

#include "Leeruitkomst.hpp"

namespace icde::domein {

// Instance operation from the class diagram.
// Remove this guard when its use case adds stateful behavior.
// NOLINTBEGIN(readability-convert-member-functions-to-static)
bool Beoordelingscriterium::toetst(const Leeruitkomst& /*leeruitkomst*/) const {
    return {};
}
// NOLINTEND(readability-convert-member-functions-to-static)

} // namespace icde::domein
