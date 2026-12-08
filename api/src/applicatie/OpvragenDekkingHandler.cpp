#include "OpvragenDekkingHandler.hpp"

#include <string>
#include <vector>

#include "Dekking.hpp"
#include "Opleiding.hpp"
#include "OpleidingRepository.hpp"

namespace icde::applicatie {

OpvragenDekkingHandler::OpvragenDekkingHandler(domein::OpleidingRepository& opleidingen)
    : opleidingen_(&opleidingen) {}

std::vector<domein::Opleiding> OpvragenDekkingHandler::geefOpleidingen() const {
    return opleidingen_->zoekAlle();
}

std::vector<domein::Dekking>
OpvragenDekkingHandler::geefDekking(const std::string& opleidingNaam) const {
    [[maybe_unused]] const auto gevonden = opleidingen_->zoek(opleidingNaam);
    return {};
}

} // namespace icde::applicatie
