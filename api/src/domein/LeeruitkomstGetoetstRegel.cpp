#include "LeeruitkomstGetoetstRegel.hpp"

#include <algorithm>
#include <memory>
#include <string>
#include <vector>

#include "Beoordelingscriterium.hpp"
#include "Leeruitkomst.hpp"
#include "OWE.hpp"
#include "OWEOnderdeel.hpp"
#include "Overtreding.hpp"
#include "Rubric.hpp"

namespace icde::domein {

std::vector<Overtreding> LeeruitkomstGetoetstRegel::controleer(const OWE& owe) const {
    const auto criteria = owe.rubric().geefCriteria();
    std::vector<Overtreding> overtredingen;
    for (const auto& leeruitkomst : owe.geefLeeruitkomsten()) {
        const bool tested = std::ranges::any_of(
            criteria, [&leeruitkomst](const std::shared_ptr<Beoordelingscriterium>& criterium) {
                return criterium->toetst(*leeruitkomst);
            });
        if (!tested) {
            overtredingen.emplace_back(
                "BR1", std::vector<std::shared_ptr<OWEOnderdeel>>{leeruitkomst},
                "Learning outcome " + std::to_string(leeruitkomst->nummer()) +
                    " is not tested by any criterion.");
        }
    }
    return overtredingen;
}

} // namespace icde::domein
