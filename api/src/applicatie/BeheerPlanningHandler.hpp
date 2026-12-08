#ifndef API_APPLICATIE_BEHEERPLANNINGHANDLER_HPP
#define API_APPLICATIE_BEHEERPLANNINGHANDLER_HPP

#include <memory>
#include <string>
#include <vector>

#include "Consistentieregel.hpp"
#include "LesDraagtBijRegel.hpp"
#include "OWERepository.hpp"
#include "Overtreding.hpp"
#include "SoortToetsmoment.hpp"
#include "ToetsdrukRegel.hpp"

namespace icde::domein {
class Beoordelingscriterium;
} // namespace icde::domein

namespace icde::applicatie {

class BeheerPlanningHandler {
public:
    explicit BeheerPlanningHandler(domein::OWERepository& owes, domein::LesDraagtBijRegel& lesRegel,
                                   domein::ToetsdrukRegel& toetsdrukRegel);
    [[nodiscard]] std::vector<std::shared_ptr<domein::Beoordelingscriterium>>
    geefCriteria(const std::string& oweCode) const;
    [[nodiscard]] std::vector<domein::Overtreding>
    toevoegenLes(const std::string& oweCode, const std::string& naam, int onderwijsweek,
                 const std::string& beschrijving, const std::vector<std::string>& criteriumCodes);
    [[nodiscard]] std::vector<domein::Overtreding>
    toevoegenToetsmoment(const std::string& oweCode, const std::string& naam,
                         domein::SoortToetsmoment soort, int startweek, int deadlineweek,
                         const std::vector<std::string>& criteriumCodes);

private:
    domein::OWERepository* owes_;
    domein::Consistentieregel* lesRegel_;
    domein::Consistentieregel* toetsdrukRegel_;
};

} // namespace icde::applicatie

#endif // API_APPLICATIE_BEHEERPLANNINGHANDLER_HPP
