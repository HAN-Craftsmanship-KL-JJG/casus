#include "OWE.hpp"

#include <algorithm>
#include <iterator>
#include <memory>
#include <string>
#include <utility>
#include <vector>

#include "Beoordelingsdimensie.hpp"
#include "Dekking.hpp"
#include "EVL.hpp"
#include "Leeruitkomst.hpp"
#include "Les.hpp"
#include "NotFoundException.hpp"
#include "OWEOnderdeel.hpp"
#include "OngeldigeInvoerException.hpp"
#include "Planning.hpp"
#include "Rubric.hpp"
#include "Toetsmoment.hpp"
#include "validation.hpp"

namespace icde::domein {

OWE::OWE(OWEData data, std::vector<std::shared_ptr<EVL>> evls, std::shared_ptr<Rubric> rubric,
         std::shared_ptr<Planning> planning, std::vector<std::shared_ptr<Leeruitkomst>> hergebruikt)
    : id_(std::move(data.id)), code_(std::move(data.code)),
      opleidingNaam_(std::move(data.opleidingNaam)), evls_(std::move(evls)),
      rubric_(std::move(rubric)), planning_(std::move(planning)),
      hergebruikt_(std::move(hergebruikt)) {
    requireNotEmpty("The code", code_);
    changeNaam(data.naam);
    changeStudiepunten(data.studiepunten);
}

std::shared_ptr<EVL> OWE::toevoegenEVL(const std::string& naam, int studiepunten) {
    // OWE finds an EVL by its naam, so two EVLs with one naam cannot be told apart.
    if (findEVL(naam)) {
        throw OngeldigeInvoerException{"The course unit already has an EVL with the name " + naam +
                                       "."};
    }
    auto evl = std::make_shared<EVL>("", studiepunten, naam);
    evls_.push_back(evl);
    return evl;
}

void OWE::verwijderEVL(const std::string& naam) {
    const auto evl = findEVL(naam);
    if (!evl) {
        throw NotFoundException{"The course unit has no EVL with the name " + naam + "."};
    }
    if (evls_.size() == 1) {
        throw OngeldigeInvoerException{"A course unit has at least one EVL."};
    }
    if (!evl->leeruitkomsten().empty()) {
        throw OngeldigeInvoerException{"The EVL still has learning outcomes."};
    }
    std::erase(evls_, evl);
}

// Unfinished instance operation from the class diagram.
// NOLINTNEXTLINE(readability-convert-member-functions-to-static)
std::shared_ptr<Leeruitkomst> OWE::toevoegenLeeruitkomst(const std::string& /*evlNaam*/,
                                                         int /*nummer*/,
                                                         const std::string& /*omschrijving*/) {
    return {};
}

void OWE::hergebruik(const std::shared_ptr<Leeruitkomst>& leeruitkomst) {
    hergebruikt_.push_back(leeruitkomst);
}

void OWE::verwijder(const OWEOnderdeel& /*onderdeel*/) {}

// OWE asks Rubric and Planning, because only they know their own lists (information hiding, K9).
bool OWE::bevat(const OWEOnderdeel& onderdeel) const {
    return std::ranges::any_of(
               geefLeeruitkomsten(),
               [&onderdeel](const auto& item) { return item->isSameAs(onderdeel); }) ||
           rubric_->bevat(onderdeel) || planning_->bevat(onderdeel);
}

std::shared_ptr<OWEOnderdeel> OWE::zoekOnderdeel(const std::string& onderdeelId) const {
    for (const auto& leeruitkomst : geefLeeruitkomsten()) {
        if (leeruitkomst->id() == onderdeelId) {
            return leeruitkomst;
        }
    }
    if (auto dimensie = rubric_->zoekOnderdeel(onderdeelId)) {
        return dimensie;
    }
    return planning_->zoekOnderdeel(onderdeelId);
}

// Unfinished instance operation from the class diagram.
std::vector<std::shared_ptr<Leeruitkomst>>
// NOLINTNEXTLINE(readability-convert-member-functions-to-static)
OWE::zoekLeeruitkomsten(const std::vector<int>& /*nummers*/) const {
    return {};
}

std::vector<std::shared_ptr<Leeruitkomst>> OWE::geefLeeruitkomsten() const {
    std::vector<std::shared_ptr<Leeruitkomst>> all;
    for (const auto& evl : evls_) {
        all.insert(all.end(), evl->leeruitkomsten().begin(), evl->leeruitkomsten().end());
    }
    all.insert(all.end(), hergebruikt_.begin(), hergebruikt_.end());
    return all;
}

// Unfinished instance operation from the class diagram.
// NOLINTNEXTLINE(readability-convert-member-functions-to-static)
std::vector<Dekking> OWE::bepaalDekking() const {
    return {};
}

void OWE::changeNaam(const std::string& naam) {
    requireNotEmpty("The name", naam);
    naam_ = naam;
}

void OWE::changeStudiepunten(int studiepunten) {
    requirePositive("The number of credits", studiepunten);
    studiepunten_ = studiepunten;
}

std::shared_ptr<EVL> OWE::findEVL(const std::string& naam) const {
    const auto found =
        std::ranges::find_if(evls_, [&naam](const auto& evl) { return evl->naam() == naam; });
    return found == evls_.end() ? nullptr : *found;
}

std::vector<std::shared_ptr<OWEOnderdeel>> OWE::listOwnOnderdelen() const {
    std::vector<std::shared_ptr<OWEOnderdeel>> onderdelen;
    for (const auto& evl : evls_) {
        std::ranges::copy(evl->leeruitkomsten(), std::back_inserter(onderdelen));
    }
    std::ranges::copy(rubric_->ownDimensies(), std::back_inserter(onderdelen));
    std::ranges::copy(planning_->ownLessen(), std::back_inserter(onderdelen));
    std::ranges::copy(planning_->ownToetsmomenten(), std::back_inserter(onderdelen));
    return onderdelen;
}

std::vector<std::shared_ptr<OWEOnderdeel>> OWE::listReusedOnderdelen() const {
    std::vector<std::shared_ptr<OWEOnderdeel>> onderdelen;
    std::ranges::copy(hergebruikt_, std::back_inserter(onderdelen));
    std::ranges::copy(rubric_->reusedDimensies(), std::back_inserter(onderdelen));
    std::ranges::copy(planning_->hergebruikteLessen(), std::back_inserter(onderdelen));
    std::ranges::copy(planning_->hergebruikteToetsmomenten(), std::back_inserter(onderdelen));
    return onderdelen;
}

const std::string& OWE::id() const {
    return id_;
}

const std::string& OWE::code() const {
    return code_;
}

const std::string& OWE::naam() const {
    return naam_;
}

const std::string& OWE::opleidingNaam() const {
    return opleidingNaam_;
}

int OWE::studiepunten() const {
    return studiepunten_;
}

const std::vector<std::shared_ptr<EVL>>& OWE::evls() const {
    return evls_;
}

Rubric& OWE::rubric() {
    return *rubric_;
}

const Rubric& OWE::rubric() const {
    return *rubric_;
}

Planning& OWE::planning() {
    return *planning_;
}

const Planning& OWE::planning() const {
    return *planning_;
}

} // namespace icde::domein
