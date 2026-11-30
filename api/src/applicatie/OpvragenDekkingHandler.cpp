#include "OpvragenDekkingHandler.hpp"

#include <string>
#include <vector>

#include "Dekking.hpp"
#include "OpleidingRepository.hpp"

namespace icde::applicatie {

OpvragenDekkingHandler::OpvragenDekkingHandler(domein::OpleidingRepository& opleidingen)
    : opleidingen_(&opleidingen) {}

// Instance operation from the class diagram.
// Remove this guard when its use case adds stateful behavior.
// NOLINTBEGIN(readability-convert-member-functions-to-static)
std::vector<domein::Dekking>
OpvragenDekkingHandler::geefDekking(const std::string& /*opleidingNaam*/) const {
    return {};
}
// NOLINTEND(readability-convert-member-functions-to-static)

} // namespace icde::applicatie
