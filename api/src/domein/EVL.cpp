#include "EVL.hpp"

#include <memory>
#include <string>

#include "Leeruitkomst.hpp"

namespace icde::domein {

// Instance operation from the class diagram.
// Remove this guard when its use case adds stateful behavior.
// NOLINTBEGIN(readability-convert-member-functions-to-static)
std::shared_ptr<Leeruitkomst> EVL::toevoegenLeeruitkomst(int /*nummer*/,
                                                         const std::string& /*omschrijving*/) {
    return {};
}
// NOLINTEND(readability-convert-member-functions-to-static)

} // namespace icde::domein
