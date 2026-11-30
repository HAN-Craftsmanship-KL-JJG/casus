#include "HergebruikOnderdeelHandler.hpp"

#include <memory>
#include <string>
#include <vector>

#include "OWEOnderdeel.hpp"
#include "OWERepository.hpp"

namespace icde::applicatie {

HergebruikOnderdeelHandler::HergebruikOnderdeelHandler(domein::OWERepository& owes)
    : owes_(&owes) {}

// Instance operation from the class diagram.
// Remove this guard when its use case adds stateful behavior.
// NOLINTBEGIN(readability-convert-member-functions-to-static)
std::vector<std::shared_ptr<domein::OWEOnderdeel>>
HergebruikOnderdeelHandler::geefGedeeldeOnderdelen(const std::string& /*oweCode*/) const {
    return {};
}
// NOLINTEND(readability-convert-member-functions-to-static)

void HergebruikOnderdeelHandler::opnemenOnderdeel(const std::string& /*oweCode*/,
                                                  const std::string& /*onderdeelId*/) {}

void HergebruikOnderdeelHandler::opnemenKopie(const std::string& /*oweCode*/,
                                              const std::string& /*onderdeelId*/) {}

} // namespace icde::applicatie
