#ifndef API_APPLICATIE_BEHEEROWEHANDLER_HPP
#define API_APPLICATIE_BEHEEROWEHANDLER_HPP

#include <memory>
#include <string>
#include <vector>

#include "OWE.hpp"
#include "OWERepository.hpp"
#include "OpleidingRepository.hpp"

namespace icde::applicatie {

// Runs the steps of UC01 (GRASP Controller, Service Layer).
// It finds and stores the objects, and the domein checks the rules (design choice S1).
class BeheerOWEHandler {
public:
    explicit BeheerOWEHandler(domein::OpleidingRepository& opleidingen,
                              domein::OWERepository& owes);

    [[nodiscard]] std::vector<std::shared_ptr<domein::OWE>>
    listOWEs(const std::string& opleidingNaam) const;
    [[nodiscard]] std::shared_ptr<domein::OWE> getOWE(const std::string& oweCode) const;
    void maakOWE(const std::string& opleidingNaam, const std::string& code, const std::string& naam,
                 int studiepunten, int aantalWeken, const std::string& evlNaam,
                 int evlStudiepunten);
    void toevoegenEVL(const std::string& oweCode, const std::string& naam, int studiepunten);
    void toevoegenLeeruitkomst(const std::string& oweCode, const std::string& evlNaam, int nummer,
                               const std::string& omschrijving);
    void verwijderOnderdeel(const std::string& oweCode, const std::string& onderdeelId);
    void verwijderEVL(const std::string& oweCode, const std::string& evlNaam);
    void verwijderOWE(const std::string& oweCode);

    // Changes one field: naam, studiepunten or aantalWeken.
    // Gives false when another user changed the field first (K8).
    [[nodiscard]] bool changeOWE(const std::string& oweCode, const std::string& field,
                                 const std::string& oldValue, const std::string& newValue);

private:
    domein::OpleidingRepository* opleidingen_;
    domein::OWERepository* owes_;
};

} // namespace icde::applicatie

#endif // API_APPLICATIE_BEHEEROWEHANDLER_HPP
