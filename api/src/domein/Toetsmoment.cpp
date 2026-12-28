#include "Toetsmoment.hpp"

#include <algorithm>
#include <memory>
#include <string>
#include <utility>
#include <vector>

#include "Beoordelingscriterium.hpp"
#include "OWE.hpp"
#include "OWEOnderdeel.hpp"
#include "OngeldigeInvoerException.hpp"
#include "Planning.hpp"
#include "SoortToetsmoment.hpp"

namespace icde::domein {

Toetsmoment::Toetsmoment(OnderdeelData data, std::string naam, SoortToetsmoment soort,
                         int startweek, int deadlineweek,
                         std::vector<std::shared_ptr<Beoordelingscriterium>> criteria)
    : OWEOnderdeel(std::move(data)), naam_(std::move(naam)), soort_(soort), startweek_(startweek),
      deadlineweek_(deadlineweek), criteria_(std::move(criteria)) {
    if (startweek > deadlineweek) {
        throw OngeldigeInvoerException{
            "The start week of an assessment is after the deadline week."};
    }
}

std::shared_ptr<OWEOnderdeel> Toetsmoment::kopieerNaar(Planning& planning) {
    // The same choice as Les::kopieerNaar, for BR14.
    return planning.toevoegenToetsmoment(naam_, soort_, startweek_, deadlineweek_, {});
}

void Toetsmoment::hergebruikIn(OWE& owe) {
    owe.planning().hergebruik(std::static_pointer_cast<Toetsmoment>(shared_from_this()));
}

std::string Toetsmoment::kind() const {
    return "ASSESSMENT";
}

std::string Toetsmoment::title() const {
    return naam_;
}

bool Toetsmoment::beoordeelt(const Beoordelingscriterium& criterium) const {
    return std::ranges::any_of(criteria_,
                               [&criterium](const auto& item) { return item.get() == &criterium; });
}

bool Toetsmoment::omvat(int week) const {
    return startweek_ <= week && week <= deadlineweek_;
}

const std::string& Toetsmoment::naam() const {
    return naam_;
}

SoortToetsmoment Toetsmoment::soortToetsmoment() const {
    return soort_;
}

int Toetsmoment::startweek() const {
    return startweek_;
}

int Toetsmoment::deadlineweek() const {
    return deadlineweek_;
}

const std::vector<std::shared_ptr<Beoordelingscriterium>>& Toetsmoment::criteria() const {
    return criteria_;
}

} // namespace icde::domein
