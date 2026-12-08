#ifndef API_DOMEIN_OWE_HPP
#define API_DOMEIN_OWE_HPP

#include <memory>
#include <string>
#include <vector>

#include "Dekking.hpp"

namespace icde::domein {

class EVL;
class Leeruitkomst;
class OWEOnderdeel;
class Planning;
class Rubric;

class OWE {
public:
    [[nodiscard]] std::shared_ptr<EVL> toevoegenEVL(const std::string& naam, int studiepunten);
    void verwijderEVL(const std::string& naam);
    [[nodiscard]] std::shared_ptr<Leeruitkomst>
    toevoegenLeeruitkomst(const std::string& evlNaam, int nummer, const std::string& omschrijving);
    void hergebruik(const std::shared_ptr<Leeruitkomst>& leeruitkomst);
    void verwijder(const OWEOnderdeel& onderdeel);
    [[nodiscard]] bool bevat(const OWEOnderdeel& onderdeel) const;
    [[nodiscard]] std::shared_ptr<OWEOnderdeel> zoekOnderdeel(const std::string& onderdeelId) const;
    [[nodiscard]] std::vector<std::shared_ptr<Leeruitkomst>>
    zoekLeeruitkomsten(const std::vector<int>& nummers) const;
    [[nodiscard]] std::vector<std::shared_ptr<Leeruitkomst>> geefLeeruitkomsten() const;
    [[nodiscard]] std::vector<Dekking> bepaalDekking() const;

private:
    std::string code_;
    std::string naam_;
    int studiepunten_{};
    std::vector<std::shared_ptr<EVL>> evls_;
    std::shared_ptr<Rubric> rubric_;
    std::shared_ptr<Planning> planning_;
    std::vector<std::shared_ptr<Leeruitkomst>> hergebruikt_;
};

} // namespace icde::domein

#endif // API_DOMEIN_OWE_HPP
