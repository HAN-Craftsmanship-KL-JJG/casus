#include "EVL.hpp"

#include <memory>
#include <string>
#include <utility>
#include <vector>

#include "Leeruitkomst.hpp"
#include "validation.hpp"

namespace icde::domein {

EVL::EVL(std::string evlId, int studiepunten, const std::string& naam,
         std::vector<std::shared_ptr<Leeruitkomst>> leeruitkomsten)
    : id_(std::move(evlId)), naam_(naam), studiepunten_(studiepunten),
      leeruitkomsten_(std::move(leeruitkomsten)) {
    requireNotEmpty("The name of the EVL", naam);
    requirePositive("The number of credits of the EVL", studiepunten);
}

// Unfinished instance operation from the class diagram.
// NOLINTNEXTLINE(readability-convert-member-functions-to-static)
std::shared_ptr<Leeruitkomst> EVL::toevoegenLeeruitkomst(int /*nummer*/,
                                                         const std::string& /*omschrijving*/) {
    return {};
}

const std::string& EVL::id() const {
    return id_;
}

const std::string& EVL::naam() const {
    return naam_;
}

int EVL::studiepunten() const {
    return studiepunten_;
}

const std::vector<std::shared_ptr<Leeruitkomst>>& EVL::leeruitkomsten() const {
    return leeruitkomsten_;
}

} // namespace icde::domein
