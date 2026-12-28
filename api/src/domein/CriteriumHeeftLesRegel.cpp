#include "CriteriumHeeftLesRegel.hpp"

#include <algorithm>
#include <memory>
#include <vector>

#include "Beoordelingscriterium.hpp"
#include "Les.hpp"
#include "OWE.hpp"
#include "OWEOnderdeel.hpp"
#include "Overtreding.hpp"
#include "Planning.hpp"
#include "Rubric.hpp"

namespace icde::domein {

std::vector<Overtreding> CriteriumHeeftLesRegel::controleer(const OWE& owe) const {
    const auto lessen = owe.planning().geefLessen();
    std::vector<Overtreding> overtredingen;
    for (const std::shared_ptr<Beoordelingscriterium>& criterium : owe.rubric().geefCriteria()) {
        const bool hasLes = std::ranges::any_of(
            lessen, [&criterium](const auto& les) { return les->dekt(*criterium); });
        if (!hasLes) {
            overtredingen.emplace_back("BR3", std::vector<std::shared_ptr<OWEOnderdeel>>{},
                                       "No lesson contributes to criterion " + criterium->code() +
                                           " " + criterium->naam() + ".",
                                       criterium);
        }
    }
    return overtredingen;
}

} // namespace icde::domein
