#ifndef API_APPLICATIE_BEHEERRUBRICHANDLER_HPP
#define API_APPLICATIE_BEHEERRUBRICHANDLER_HPP

#include <map>
#include <string>
#include <vector>

#include "OWERepository.hpp"

namespace icde::applicatie {

class BeheerRubricHandler {
public:
    explicit BeheerRubricHandler(domein::OWERepository& owes);
    void toevoegenDimensie(const std::string& oweCode, const std::string& naam,
                           const std::string& criteriumCode, const std::string& criteriumNaam,
                           int weging, int minimumscore, const std::string& uitleg,
                           const std::map<int, std::string>& niveaus,
                           const std::vector<int>& leeruitkomstNummers);
    void toevoegenCriterium(const std::string& oweCode, const std::string& dimensieNaam,
                            const std::string& code, const std::string& naam, int weging,
                            int minimumscore, const std::string& uitleg,
                            const std::map<int, std::string>& niveaus,
                            const std::vector<int>& leeruitkomstNummers);
    void verwijderCriterium(const std::string& oweCode, const std::string& dimensieNaam,
                            const std::string& code);

private:
    domein::OWERepository* owes_;
};

} // namespace icde::applicatie

#endif // API_APPLICATIE_BEHEERRUBRICHANDLER_HPP
