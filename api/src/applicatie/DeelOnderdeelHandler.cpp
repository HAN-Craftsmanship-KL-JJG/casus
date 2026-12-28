#include "DeelOnderdeelHandler.hpp"

#include <memory>
#include <string>

#include "NotFoundException.hpp"
#include "OWEOnderdeel.hpp"
#include "OWERepository.hpp"
#include "findOWE.hpp"

namespace icde::applicatie {

DeelOnderdeelHandler::DeelOnderdeelHandler(domein::OWERepository& owes) : owes_(&owes) {}

// The class diagram gives these parameters.
// NOLINTNEXTLINE(bugprone-easily-swappable-parameters)
void DeelOnderdeelHandler::deel(const std::string& oweCode, const std::string& onderdeelId) {
    const auto owe = findOWE(*owes_, oweCode);
    const std::shared_ptr<domein::OWEOnderdeel> onderdeel = owe->zoekOnderdeel(onderdeelId);
    if (!onderdeel) {
        throw domein::NotFoundException{"This course unit does not have this part."};
    }
    if (onderdeel->isShared()) {
        return;
    }
    onderdeel->deel();
    // Only this field changes, as in K8.
    // The result does not matter: false means that someone else has shared it a moment earlier,
    // and then the goal of the user is reached as well.
    static_cast<void>(owes_->wijzigVeld(onderdeel->id(), "OWEOnderdeel.gedeeld", "false", "true"));
}

} // namespace icde::applicatie
