#ifndef API_APPLICATIE_BEHEEROWEHANDLER_HPP
#define API_APPLICATIE_BEHEEROWEHANDLER_HPP

#include <string>

#include "OWERepository.hpp"
#include "OpleidingRepository.hpp"

namespace icde::applicatie {

class BeheerOWEHandler {
public:
    explicit BeheerOWEHandler(domein::OpleidingRepository& opleidingen,
                              domein::OWERepository& owes);
    void maakOWE(const std::string& opleidingNaam, const std::string& code, const std::string& naam,
                 int studiepunten, int aantalWeken, const std::string& evlNaam,
                 int evlStudiepunten);
    void toevoegenEVL(const std::string& oweCode, const std::string& naam, int studiepunten);
    void toevoegenLeeruitkomst(const std::string& oweCode, const std::string& evlNaam, int nummer,
                               const std::string& omschrijving);
    void verwijderOnderdeel(const std::string& oweCode, const std::string& onderdeelId);
    void verwijderEVL(const std::string& oweCode, const std::string& evlNaam);
    void verwijderOWE(const std::string& oweCode);

private:
    domein::OpleidingRepository* opleidingen_;
    domein::OWERepository* owes_;
};

} // namespace icde::applicatie

#endif // API_APPLICATIE_BEHEEROWEHANDLER_HPP
