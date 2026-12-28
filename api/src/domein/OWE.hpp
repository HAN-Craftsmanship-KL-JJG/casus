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

// The fields of an OWE itself, without its onderdelen.
// A struct, for the same reason as CriteriumData.
struct OWEData {
    // Empty for a new OWE, see OnderdeelData.
    std::string id;
    std::string code;
    std::string naam;
    // The naam, not the Opleiding itself: the repository needs only this key to store the OWE
    // (Foreign Key Mapping), and an OWE that points back to its Opleiding makes a cycle.
    std::string opleidingNaam;
    int studiepunten{};
};

class OWE {
public:
    // Throws when the data breaks BR8.
    OWE(OWEData data, std::vector<std::shared_ptr<EVL>> evls, std::shared_ptr<Rubric> rubric,
        std::shared_ptr<Planning> planning,
        std::vector<std::shared_ptr<Leeruitkomst>> hergebruikt = {});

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

    // Change one field, with the same rules as for a new OWE (BR8).
    // There is no operation for the code: the API finds an OWE by its code.
    void changeNaam(const std::string& naam);
    void changeStudiepunten(int studiepunten);

    // Empty when the OWE has no EVL with this naam.
    [[nodiscard]] std::shared_ptr<EVL> findEVL(const std::string& naam) const;
    // Own and reused onderdelen apart, because only the OWE of origin may change an onderdeel
    // (BR7).
    [[nodiscard]] std::vector<std::shared_ptr<OWEOnderdeel>> listOwnOnderdelen() const;
    [[nodiscard]] std::vector<std::shared_ptr<OWEOnderdeel>> listReusedOnderdelen() const;

    [[nodiscard]] const std::string& id() const;
    [[nodiscard]] const std::string& code() const;
    [[nodiscard]] const std::string& naam() const;
    [[nodiscard]] const std::string& opleidingNaam() const;
    [[nodiscard]] int studiepunten() const;
    [[nodiscard]] const std::vector<std::shared_ptr<EVL>>& evls() const;
    [[nodiscard]] Rubric& rubric();
    [[nodiscard]] const Rubric& rubric() const;
    [[nodiscard]] Planning& planning();
    [[nodiscard]] const Planning& planning() const;

private:
    std::string id_;
    std::string code_;
    std::string naam_;
    std::string opleidingNaam_;
    int studiepunten_{};
    std::vector<std::shared_ptr<EVL>> evls_;
    std::shared_ptr<Rubric> rubric_;
    std::shared_ptr<Planning> planning_;
    std::vector<std::shared_ptr<Leeruitkomst>> hergebruikt_;
};

} // namespace icde::domein

#endif // API_DOMEIN_OWE_HPP
