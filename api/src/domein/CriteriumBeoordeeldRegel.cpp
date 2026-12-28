#include "CriteriumBeoordeeldRegel.hpp"

#include <algorithm>
#include <memory>
#include <vector>

#include "Beoordelingscriterium.hpp"
#include "OWE.hpp"
#include "OWEOnderdeel.hpp"
#include "Overtreding.hpp"
#include "Planning.hpp"
#include "Rubric.hpp"
#include "Toetsmoment.hpp"

namespace icde::domein {

std::vector<Overtreding> CriteriumBeoordeeldRegel::controleer(const OWE& owe) const {
    const auto toetsmomenten = owe.planning().geefToetsmomenten();
    std::vector<Overtreding> overtredingen;
    for (const std::shared_ptr<Beoordelingscriterium>& criterium : owe.rubric().geefCriteria()) {
        const bool beoordeeld =
            std::ranges::any_of(toetsmomenten, [&criterium](const auto& toetsmoment) {
                return toetsmoment->beoordeelt(*criterium);
            });
        if (!beoordeeld) {
            overtredingen.emplace_back("BR4", std::vector<std::shared_ptr<OWEOnderdeel>>{},
                                       "Criterion " + criterium->code() + " " + criterium->naam() +
                                           " is not assessed in any assessment.",
                                       criterium);
        }
    }
    return overtredingen;
}

} // namespace icde::domein
