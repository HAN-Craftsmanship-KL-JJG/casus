#include "Beoordelingscriterium.hpp"

#include <algorithm>

#include "Leeruitkomst.hpp"

namespace icde::domein {

bool Beoordelingscriterium::toetst(const Leeruitkomst& leeruitkomst) const {
    return std::ranges::any_of(
        leeruitkomsten_, [&leeruitkomst](const auto& item) { return item.get() == &leeruitkomst; });
}

} // namespace icde::domein
