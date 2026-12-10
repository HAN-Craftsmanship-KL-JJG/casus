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
// modernize-use-string-view: the finished operation builds new text, so it returns a string.
// NOLINTNEXTLINE(readability-convert-member-functions-to-static,modernize-use-string-view)
std::string Documentsjabloon::maakInhoud(const OWE& /*owe*/,
                                         const std::vector<std::string>& /*onderdelen*/) const {
    return {};
}

} // namespace icde::domein
