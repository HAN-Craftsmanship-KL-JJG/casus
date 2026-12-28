#include "HergebruikOnderdeelHandler.hpp"

#include <memory>
#include <string>
#include <vector>

#include "Kopieerbaar.hpp"
#include "NotFoundException.hpp"
#include "OWE.hpp"
#include "OWEOnderdeel.hpp"
#include "OWERepository.hpp"
#include "OngeldigeInvoerException.hpp"
#include "findOWE.hpp"

namespace icde::applicatie {

HergebruikOnderdeelHandler::HergebruikOnderdeelHandler(domein::OWERepository& owes)
    : owes_(&owes) {}

std::vector<std::shared_ptr<domein::OWEOnderdeel>>
HergebruikOnderdeelHandler::geefGedeeldeOnderdelen(const std::string& oweCode) const {
    const auto owe = findOWE(*owes_, oweCode);
    auto onderdelen = owes_->zoekGedeeldeOnderdelen();
    std::erase_if(onderdelen, [&owe](const auto& onderdeel) { return owe->bevat(*onderdeel); });
    return onderdelen;
}

// The class diagram gives these parameters.
// NOLINTNEXTLINE(bugprone-easily-swappable-parameters)
void HergebruikOnderdeelHandler::opnemenOnderdeel(const std::string& oweCode,
                                                  const std::string& onderdeelId) {
    const auto owe = findOWE(*owes_, oweCode);
    const auto onderdeel = findShared(onderdeelId);
    // The list of step 2 leaves these out, but it can be old when two developers work together.
    // The OWE has what the user wants, so this is no mistake.
    if (owe->bevat(*onderdeel)) {
        return;
    }
    // The onderdeel chooses the list it belongs in, so there is no if per kind here (Polymorphism).
    onderdeel->hergebruikIn(*owe);
    owes_->bewaar(*owe);
}

// The class diagram gives these parameters.
// NOLINTNEXTLINE(bugprone-easily-swappable-parameters)
void HergebruikOnderdeelHandler::opnemenKopie(const std::string& oweCode,
                                              const std::string& onderdeelId) {
    const auto owe = findOWE(*owes_, oweCode);
    // Asks for the ability to copy, not for the kind.
    // Only les and toetsmoment implement Kopieerbaar, so the other kinds need no operation that
    // always fails (Interface Segregation Principle, Liskov Substitution Principle).
    const auto onderdeel = std::dynamic_pointer_cast<domein::Kopieerbaar>(findShared(onderdeelId));
    if (!onderdeel) {
        throw domein::OngeldigeInvoerException{"Only a lesson or an assessment can be copied."};
    }
    static_cast<void>(onderdeel->kopieerNaar(owe->planning()));
    owes_->bewaar(*owe);
}

std::shared_ptr<domein::OWEOnderdeel>
HergebruikOnderdeelHandler::findShared(const std::string& onderdeelId) const {
    auto onderdeel = owes_->zoekGedeeldOnderdeel(onderdeelId);
    if (!onderdeel) {
        throw domein::NotFoundException{"The shared part does not exist any more."};
    }
    return onderdeel;
}

} // namespace icde::applicatie
