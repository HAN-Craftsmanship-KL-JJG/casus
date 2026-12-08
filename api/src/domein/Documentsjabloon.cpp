#include "Documentsjabloon.hpp"

#include <string>
#include <vector>

#include "OWE.hpp"

namespace icde::domein {

// Unfinished instance operation from the class diagram.
std::vector<std::string>
// NOLINTNEXTLINE(readability-convert-member-functions-to-static)
Documentsjabloon::zoekOntbrekendeGegevens(const OWE& /*owe*/,
                                          const std::vector<std::string>& /*onderdelen*/) const {
    return {};
}

// Unfinished instance operation from the class diagram.
// NOLINTNEXTLINE(readability-convert-member-functions-to-static)
std::string Documentsjabloon::maakInhoud(const OWE& /*owe*/,
                                         const std::vector<std::string>& /*onderdelen*/) const {
    return {};
}

} // namespace icde::domein
