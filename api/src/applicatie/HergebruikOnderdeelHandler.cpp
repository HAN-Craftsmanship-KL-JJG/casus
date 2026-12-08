#include "HergebruikOnderdeelHandler.hpp"

#include <memory>
#include <string>
#include <vector>

#include "OWEOnderdeel.hpp"
#include "OWERepository.hpp"

namespace icde::applicatie {

HergebruikOnderdeelHandler::HergebruikOnderdeelHandler(domein::OWERepository& owes)
    : owes_(&owes) {}

std::vector<std::shared_ptr<domein::OWEOnderdeel>>
HergebruikOnderdeelHandler::geefGedeeldeOnderdelen(const std::string& oweCode) const {
    [[maybe_unused]] const auto gevonden = owes_->zoek(oweCode);
    return {};
}

void HergebruikOnderdeelHandler::opnemenOnderdeel(const std::string& /*oweCode*/,
                                                  const std::string& /*onderdeelId*/) {}

void HergebruikOnderdeelHandler::opnemenKopie(const std::string& /*oweCode*/,
                                              const std::string& /*onderdeelId*/) {}

} // namespace icde::applicatie
