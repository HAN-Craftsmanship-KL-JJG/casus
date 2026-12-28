#include "BeheerOWEHandler.hpp"

#include <charconv>
#include <memory>
#include <string>
#include <system_error>
#include <vector>

#include "EVL.hpp"
#include "NotFoundException.hpp"
#include "OWE.hpp"
#include "OWEOnderdeel.hpp"
#include "OWERepository.hpp"
#include "OngeldigeInvoerException.hpp"
#include "Opleiding.hpp"
#include "OpleidingRepository.hpp"
#include "Planning.hpp"
#include "findOWE.hpp"

namespace icde::applicatie {

namespace {

// wijzigVeld takes every value as text, so one operation works for every field.
// The domein wants a number for a number field, and this makes one.
int readNumber(const std::string& value) {
    int number = 0;
    const char* const end = std::to_address(value.end());
    const auto [readUntil, error] = std::from_chars(std::to_address(value.begin()), end, number);
    if (error != std::errc{} || readUntil != end) {
        throw domein::OngeldigeInvoerException{"\"" + value + "\" is not a whole number."};
    }
    return number;
}

domein::OngeldigeInvoerException unknownField(const std::string& field) {
    return domein::OngeldigeInvoerException{"The field " + field + " cannot be changed."};
}

domein::NotFoundException unknownOpleiding(const std::string& opleidingNaam) {
    return domein::NotFoundException{"The programme " + opleidingNaam + " does not exist."};
}

} // namespace

BeheerOWEHandler::BeheerOWEHandler(domein::OpleidingRepository& opleidingen,
                                   domein::OWERepository& owes)
    : opleidingen_(&opleidingen), owes_(&owes) {}

std::vector<std::shared_ptr<domein::OWE>>
BeheerOWEHandler::listOWEs(const std::string& opleidingNaam) const {
    if (!opleidingen_->zoek(opleidingNaam)) {
        throw unknownOpleiding(opleidingNaam);
    }
    auto owes = owes_->zoekAlle();
    std::erase_if(
        owes, [&opleidingNaam](const auto& owe) { return owe->opleidingNaam() != opleidingNaam; });
    return owes;
}

std::shared_ptr<domein::OWE> BeheerOWEHandler::getOWE(const std::string& oweCode) const {
    return findOWE(*owes_, oweCode);
}

// The class diagram gives these parameters, and rest fills them by name from the JSON.
// NOLINTNEXTLINE(bugprone-easily-swappable-parameters)
void BeheerOWEHandler::maakOWE(const std::string& opleidingNaam, const std::string& code,
                               const std::string& naam, int studiepunten, int aantalWeken,
                               const std::string& evlNaam, int evlStudiepunten) {
    auto opleiding = opleidingen_->zoek(opleidingNaam);
    if (!opleiding) {
        throw unknownOpleiding(opleidingNaam);
    }
    // The handler checks this, because an Opleiding does not know the OWEs of other opleidingen.
    if (owes_->zoek(code)) {
        throw domein::OngeldigeInvoerException{"The code " + code + " is already in use."};
    }
    const auto owe =
        opleiding->maakOWE(code, naam, studiepunten, aantalWeken, evlNaam, evlStudiepunten);
    owes_->bewaar(*owe);
}

// The class diagram gives these parameters.
// NOLINTNEXTLINE(bugprone-easily-swappable-parameters)
void BeheerOWEHandler::toevoegenEVL(const std::string& oweCode, const std::string& naam,
                                    int studiepunten) {
    const auto owe = findOWE(*owes_, oweCode);
    static_cast<void>(owe->toevoegenEVL(naam, studiepunten));
    owes_->bewaar(*owe);
}

void BeheerOWEHandler::toevoegenLeeruitkomst(const std::string& /*oweCode*/,
                                             const std::string& /*evlNaam*/, int /*nummer*/,
                                             const std::string& /*omschrijving*/) {}

void BeheerOWEHandler::verwijderOnderdeel(const std::string& /*oweCode*/,
                                          const std::string& /*onderdeelId*/) {}

// The class diagram gives these parameters.
// NOLINTNEXTLINE(bugprone-easily-swappable-parameters)
void BeheerOWEHandler::verwijderEVL(const std::string& oweCode, const std::string& evlNaam) {
    const auto owe = findOWE(*owes_, oweCode);
    const std::shared_ptr<domein::EVL> evl = owe->findEVL(evlNaam);
    // Checks the rules of BR8 and BR9, and throws when the EVL does not exist.
    owe->verwijderEVL(evlNaam);
    owes_->verwijderEVL(*evl);
}

void BeheerOWEHandler::verwijderOWE(const std::string& oweCode) {
    const auto owe = findOWE(*owes_, oweCode);
    // BR13. Only the repository knows the other OWEs, so the OWE cannot check this itself.
    for (const auto& onderdeel : owe->listOwnOnderdelen()) {
        if (owes_->wordtHergebruikt(onderdeel->id())) {
            throw domein::OngeldigeInvoerException{"Another course unit reuses \"" +
                                                   onderdeel->title() + "\"."};
        }
    }
    owes_->verwijder(*owe);
}

// First the domein checks the new value with the same rules as for a new OWE.
// Then the repository changes only this field, so the changes of others stay (K8).
// The class diagram gives these parameters.
// NOLINTNEXTLINE(bugprone-easily-swappable-parameters)
bool BeheerOWEHandler::changeOWE(const std::string& oweCode, const std::string& field,
                                 const std::string& oldValue, const std::string& newValue) {
    const auto owe = findOWE(*owes_, oweCode);
    if (field == "naam") {
        owe->changeNaam(newValue);
    } else if (field == "studiepunten") {
        owe->changeStudiepunten(readNumber(newValue));
    } else if (field == "aantalWeken") {
        owe->planning().changeAantalWeken(readNumber(newValue));
    } else {
        throw unknownField(field);
    }
    return owes_->wijzigVeld(owe->id(), "OWE." + field, oldValue, newValue);
}

} // namespace icde::applicatie
