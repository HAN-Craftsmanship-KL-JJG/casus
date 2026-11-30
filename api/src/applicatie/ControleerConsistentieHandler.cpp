#include "ControleerConsistentieHandler.hpp"

#include <memory>
#include <string>
#include <utility>
#include <vector>

#include "Consistentieregel.hpp"
#include "OWERepository.hpp"
#include "Overtreding.hpp"

namespace icde::applicatie {

ControleerConsistentieHandler::ControleerConsistentieHandler(
    domein::OWERepository& owes,
    std::vector<std::shared_ptr<const domein::Consistentieregel>> regels)
    : owes_(&owes), regels_(std::move(regels)) {}

// Instance operation from the class diagram.
// Remove this guard when its use case adds stateful behavior.
// NOLINTBEGIN(readability-convert-member-functions-to-static)
std::vector<domein::Overtreding>
ControleerConsistentieHandler::controleer(const std::string& /*oweCode*/) const {
    return {};
}
// NOLINTEND(readability-convert-member-functions-to-static)

} // namespace icde::applicatie
