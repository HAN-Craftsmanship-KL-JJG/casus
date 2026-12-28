#include "ControleerConsistentieHandler.hpp"

#include <string>
#include <utility>
#include <vector>

#include "Consistentieregel.hpp"
#include "OWERepository.hpp"
#include "OngeldigeInvoerException.hpp"
#include "Overtreding.hpp"
#include "findOWE.hpp"

namespace icde::applicatie {

ControleerConsistentieHandler::ControleerConsistentieHandler(
    domein::OWERepository& owes, std::vector<const domein::Consistentieregel*> regels)
    : owes_(&owes), regels_(std::move(regels)) {}

std::vector<domein::Overtreding>
ControleerConsistentieHandler::controleer(const std::string& oweCode) const {
    const auto owe = findOWE(*owes_, oweCode);
    // Without leeruitkomsten there is nothing to check, so "no mistakes" would mislead (flow 2A).
    if (owe->geefLeeruitkomsten().empty()) {
        throw domein::OngeldigeInvoerException{"The course unit has no learning outcomes."};
    }
    std::vector<domein::Overtreding> overtredingen;
    for (const auto* const regel : regels_) {
        const auto found = regel->controleer(*owe);
        overtredingen.insert(overtredingen.end(), found.begin(), found.end());
    }
    return overtredingen;
}

} // namespace icde::applicatie
