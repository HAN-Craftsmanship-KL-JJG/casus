#include "ControleerConsistentieHandler.hpp"

#include <string>
#include <utility>
#include <vector>

#include "Consistentieregel.hpp"
#include "OWERepository.hpp"
#include "Overtreding.hpp"

namespace icde::applicatie {

ControleerConsistentieHandler::ControleerConsistentieHandler(
    domein::OWERepository& owes, std::vector<const domein::Consistentieregel*> regels)
    : owes_(&owes), regels_(std::move(regels)) {}

std::vector<domein::Overtreding>
ControleerConsistentieHandler::controleer(const std::string& oweCode) const {
    [[maybe_unused]] const auto gevonden = owes_->zoek(oweCode);
    return {};
}

} // namespace icde::applicatie
