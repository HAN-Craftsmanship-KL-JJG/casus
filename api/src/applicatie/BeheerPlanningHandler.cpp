#include "BeheerPlanningHandler.hpp"

#include <memory>
#include <string>
#include <vector>

#include "Beoordelingscriterium.hpp"
#include "LesDraagtBijRegel.hpp"
#include "OWERepository.hpp"
#include "Overtreding.hpp"
#include "SoortToetsmoment.hpp"
#include "ToetsdrukRegel.hpp"

namespace icde::applicatie {

BeheerPlanningHandler::BeheerPlanningHandler(domein::OWERepository& owes,
                                             domein::LesDraagtBijRegel& lesRegel,
                                             domein::ToetsdrukRegel& toetsdrukRegel)
    : owes_(&owes), lesRegel_(&lesRegel), toetsdrukRegel_(&toetsdrukRegel) {}

// Instance operation from the class diagram.
// Remove this guard when its use case adds stateful behavior.
// NOLINTBEGIN(readability-convert-member-functions-to-static)
std::vector<std::shared_ptr<domein::Beoordelingscriterium>>
BeheerPlanningHandler::geefCriteria(const std::string& /*oweCode*/) const {
    return {};
}
// NOLINTEND(readability-convert-member-functions-to-static)

// Instance operation from the class diagram.
// Remove this guard when its use case adds stateful behavior.
// NOLINTBEGIN(readability-convert-member-functions-to-static)
std::vector<domein::Overtreding>
BeheerPlanningHandler::toevoegenLes(const std::string& /*oweCode*/, const std::string& /*naam*/,
                                    int /*onderwijsweek*/, const std::string& /*beschrijving*/,
                                    const std::vector<std::string>& /*criteriumCodes*/) {
    return {};
}
// NOLINTEND(readability-convert-member-functions-to-static)

// Instance operation from the class diagram.
// Remove this guard when its use case adds stateful behavior.
// NOLINTBEGIN(readability-convert-member-functions-to-static)
std::vector<domein::Overtreding> BeheerPlanningHandler::toevoegenToetsmoment(
    const std::string& /*oweCode*/, const std::string& /*naam*/, domein::SoortToetsmoment /*soort*/,
    int /*startweek*/, int /*deadlineweek*/, const std::vector<std::string>& /*criteriumCodes*/) {
    return {};
}
// NOLINTEND(readability-convert-member-functions-to-static)

} // namespace icde::applicatie
