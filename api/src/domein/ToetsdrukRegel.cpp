#include "ToetsdrukRegel.hpp"

#include <algorithm>
#include <iterator>
#include <memory>
#include <string>
#include <utility>
#include <vector>

#include "OWE.hpp"
#include "OWEOnderdeel.hpp"
#include "Overtreding.hpp"
#include "Planning.hpp"
#include "Toetsmoment.hpp"

namespace icde::domein {

ToetsdrukRegel::ToetsdrukRegel(int maximum) : maximum_(maximum) {}

std::vector<Overtreding> ToetsdrukRegel::controleer(const OWE& owe) const {
    const auto toetsmomenten = owe.planning().geefToetsmomenten();
    std::vector<Overtreding> overtredingen;
    for (int week = 1; week <= owe.planning().aantalWeken(); ++week) {
        std::vector<std::shared_ptr<OWEOnderdeel>> running;
        std::ranges::copy_if(toetsmomenten, std::back_inserter(running),
                             [week](const auto& toetsmoment) { return toetsmoment->omvat(week); });
        if (std::cmp_greater(running.size(), maximum_)) {
            const std::string melding = "In week " + std::to_string(week) + " there are " +
                                        std::to_string(running.size()) +
                                        " assessments at the same time, and the maximum is " +
                                        std::to_string(maximum_) + ".";
            overtredingen.emplace_back("BR5", running, melding);
        }
    }
    return overtredingen;
}

} // namespace icde::domein
