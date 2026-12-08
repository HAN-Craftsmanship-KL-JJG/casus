#include "EVL.hpp"

#include <memory>
#include <string>

#include "Leeruitkomst.hpp"

namespace icde::domein {

// Unfinished instance operation from the class diagram.
// NOLINTNEXTLINE(readability-convert-member-functions-to-static)
std::shared_ptr<Leeruitkomst> EVL::toevoegenLeeruitkomst(int /*nummer*/,
                                                         const std::string& /*omschrijving*/) {
    return {};
}

} // namespace icde::domein
