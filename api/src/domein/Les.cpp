#include "Les.hpp"

#include <algorithm>

#include <memory>

#include "Beoordelingscriterium.hpp"
#include "OWE.hpp"
#include "OWEOnderdeel.hpp"
#include "Planning.hpp"

namespace icde::domein {

std::shared_ptr<OWEOnderdeel> Les::kopieerNaar(Planning& /*planning*/) {
    return {};
}

void Les::hergebruikIn(OWE& /*owe*/) {}

bool Les::heeftCriteria() const {
    return !criteria_.empty();
}

bool Les::dekt(const Beoordelingscriterium& criterium) const {
    return std::ranges::any_of(criteria_,
                               [&criterium](const auto& item) { return item.get() == &criterium; });
}

} // namespace icde::domein
