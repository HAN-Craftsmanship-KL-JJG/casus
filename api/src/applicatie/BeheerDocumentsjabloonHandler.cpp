#include "BeheerDocumentsjabloonHandler.hpp"

#include <string>
#include <vector>

#include "DocumentsjabloonRepository.hpp"
#include "SoortDocument.hpp"

namespace icde::applicatie {

BeheerDocumentsjabloonHandler::BeheerDocumentsjabloonHandler(
    domein::DocumentsjabloonRepository& sjablonen)
    : sjablonen_(&sjablonen) {}

void BeheerDocumentsjabloonHandler::toevoegenSjabloon(
    const std::string& /*naam*/, domein::SoortDocument /*soort*/,
    const std::vector<std::string>& /*onderdelen*/, const std::string& /*opmaak*/) {}

} // namespace icde::applicatie
