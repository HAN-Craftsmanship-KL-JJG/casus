#include "GenereerDocumentHandler.hpp"

#include <cstddef>
#include <memory>
#include <string>
#include <vector>

#include "Bestandstype.hpp"
#include "Documentomzetter.hpp"
#include "Documentsjabloon.hpp"
#include "DocumentsjabloonRepository.hpp"
#include "OWERepository.hpp"

namespace icde::applicatie {

GenereerDocumentHandler::GenereerDocumentHandler(domein::OWERepository& owes,
                                                 domein::DocumentsjabloonRepository& sjablonen,
                                                 domein::Documentomzetter& omzetter)
    : owes_(&owes), sjablonen_(&sjablonen), omzetter_(&omzetter) {}

// Instance operation from the class diagram.
// Remove this guard when its use case adds stateful behavior.
// NOLINTBEGIN(readability-convert-member-functions-to-static)
std::vector<std::shared_ptr<domein::Documentsjabloon>>
GenereerDocumentHandler::geefSjablonen() const {
    return {};
}
// NOLINTEND(readability-convert-member-functions-to-static)

// Instance operation from the class diagram.
// Remove this guard when its use case adds stateful behavior.
// NOLINTBEGIN(readability-convert-member-functions-to-static)
std::vector<std::byte> GenereerDocumentHandler::genereer(
    const std::string& /*oweCode*/, const std::string& /*sjabloonNaam*/,
    const std::vector<std::string>& /*onderdelen*/, domein::Bestandstype /*bestandstype*/) {
    return {};
}
// NOLINTEND(readability-convert-member-functions-to-static)

} // namespace icde::applicatie
