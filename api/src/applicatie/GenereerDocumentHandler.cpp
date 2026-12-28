#include "GenereerDocumentHandler.hpp"

#include <cstddef>
#include <memory>
#include <string>
#include <vector>

#include "Bestandstype.hpp"
#include "Documentomzetter.hpp"
#include "Documentsjabloon.hpp"
#include "DocumentsjabloonRepository.hpp"
#include "NotFoundException.hpp"
#include "OWERepository.hpp"
#include "OngeldigeInvoerException.hpp"
#include "findOWE.hpp"

namespace icde::applicatie {

GenereerDocumentHandler::GenereerDocumentHandler(domein::OWERepository& owes,
                                                 domein::DocumentsjabloonRepository& sjablonen,
                                                 domein::Documentomzetter& omzetter)
    : owes_(&owes), sjablonen_(&sjablonen), omzetter_(&omzetter) {}

std::vector<std::shared_ptr<domein::Documentsjabloon>>
GenereerDocumentHandler::geefSjablonen() const {
    return sjablonen_->zoekAlle();
}

// The class diagram gives these parameters.
// NOLINTNEXTLINE(bugprone-easily-swappable-parameters)
std::vector<std::byte> GenereerDocumentHandler::genereer(const std::string& oweCode,
                                                         const std::string& sjabloonNaam,
                                                         const std::vector<std::string>& onderdelen,
                                                         domein::Bestandstype bestandstype) {
    const auto owe = findOWE(*owes_, oweCode);
    const auto sjabloon = sjablonen_->zoek(sjabloonNaam);
    if (!sjabloon) {
        throw domein::NotFoundException{"The template " + sjabloonNaam + " does not exist."};
    }
    // Before the call to the documentserver, because that call is slow and cannot explain what is
    // missing (flow 4A).
    const auto missing = sjabloon->zoekOntbrekendeGegevens(*owe, onderdelen);
    if (!missing.empty()) {
        std::string names;
        for (const auto& onderdeel : missing) {
            names += (names.empty() ? "" : ", ") + onderdeel;
        }
        throw domein::OngeldigeInvoerException{"The course unit has no data for: " + names + "."};
    }
    return omzetter_->zetOm(sjabloon->maakInhoud(*owe, onderdelen), sjabloon->opmaak(),
                            bestandstype);
}

} // namespace icde::applicatie
