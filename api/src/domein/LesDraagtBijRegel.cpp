#include "LesDraagtBijRegel.hpp"

#include <memory>
#include <vector>

#include "Les.hpp"
#include "OWE.hpp"
#include "OWEOnderdeel.hpp"
#include "Overtreding.hpp"
#include "Planning.hpp"

namespace icde::domein {

std::vector<Overtreding> LesDraagtBijRegel::controleer(const OWE& owe) const {
    std::vector<Overtreding> overtredingen;
    for (const auto& les : owe.planning().geefLessen()) {
        if (!les->heeftCriteria()) {
            overtredingen.emplace_back("BR2", std::vector<std::shared_ptr<OWEOnderdeel>>{les},
                                       "Lesson " + les->title() +
                                           " does not contribute to any criterion.");
        }
    }
    return overtredingen;
}

} // namespace icde::domein
