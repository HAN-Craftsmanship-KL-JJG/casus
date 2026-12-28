#include "Les.hpp"

#include <algorithm>
#include <memory>
#include <string>
#include <utility>
#include <vector>

#include "Beoordelingscriterium.hpp"
#include "OWE.hpp"
#include "OWEOnderdeel.hpp"
#include "Planning.hpp"

namespace icde::domein {

Les::Les(OnderdeelData data, std::string naam, int onderwijsweek, std::string beschrijving,
         std::vector<std::shared_ptr<Beoordelingscriterium>> criteria)
    : OWEOnderdeel(std::move(data)), naam_(std::move(naam)), onderwijsweek_(onderwijsweek),
      beschrijving_(std::move(beschrijving)), criteria_(std::move(criteria)) {}

std::shared_ptr<OWEOnderdeel> Les::kopieerNaar(Planning& planning) {
    // Through toevoegenLes, so Planning checks the week as for any new les (design choice S3).
    // Without criteria, because those belong to the other OWE (BR11).
    return planning.toevoegenLes(naam_, onderwijsweek_, beschrijving_, {});
}

void Les::hergebruikIn(OWE& owe) {
    owe.planning().hergebruik(std::static_pointer_cast<Les>(shared_from_this()));
}

std::string Les::kind() const {
    return "LESSON";
}

std::string Les::title() const {
    return naam_;
}

bool Les::heeftCriteria() const {
    return !criteria_.empty();
}

bool Les::dekt(const Beoordelingscriterium& criterium) const {
    return std::ranges::any_of(criteria_,
                               [&criterium](const auto& item) { return item.get() == &criterium; });
}

const std::string& Les::naam() const {
    return naam_;
}

int Les::onderwijsweek() const {
    return onderwijsweek_;
}

const std::string& Les::beschrijving() const {
    return beschrijving_;
}

const std::vector<std::shared_ptr<Beoordelingscriterium>>& Les::criteria() const {
    return criteria_;
}

} // namespace icde::domein
