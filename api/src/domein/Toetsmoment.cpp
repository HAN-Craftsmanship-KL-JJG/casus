#include "Toetsmoment.hpp"

#include <algorithm>

#include <memory>

#include "Beoordelingscriterium.hpp"
#include "OWE.hpp"
#include "OWEOnderdeel.hpp"
#include "Planning.hpp"

namespace icde::domein {

std::shared_ptr<OWEOnderdeel> Toetsmoment::kopieerNaar(Planning& /*planning*/) {
    return {};
}

void Toetsmoment::hergebruikIn(OWE& /*owe*/) {}

bool Toetsmoment::beoordeelt(const Beoordelingscriterium& criterium) const {
    return std::ranges::any_of(criteria_,
                               [&criterium](const auto& item) { return item.get() == &criterium; });
}

bool Toetsmoment::omvat(int week) const {
    return startweek_ <= week && week <= deadlineweek_;
}

} // namespace icde::domein
