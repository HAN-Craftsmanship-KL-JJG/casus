#ifndef API_DOMEIN_RUBRIC_HPP
#define API_DOMEIN_RUBRIC_HPP

#include <map>
#include <memory>
#include <string>
#include <vector>

namespace icde::domein {

class Beoordelingscriterium;
class Beoordelingsdimensie;
class Leeruitkomst;
class OWEOnderdeel;

class Rubric {
public:
    Rubric() = default;
    Rubric(std::vector<std::shared_ptr<Beoordelingsdimensie>> dimensies,
           std::vector<std::shared_ptr<Beoordelingsdimensie>> hergebruikt);

    [[nodiscard]] std::shared_ptr<Beoordelingsdimensie>
    toevoegenDimensie(const std::string& naam, const std::string& criteriumCode,
                      const std::string& criteriumNaam, int weging, int minimumscore,
                      const std::string& uitleg, const std::map<int, std::string>& niveaus,
                      const std::vector<std::shared_ptr<Leeruitkomst>>& leeruitkomsten);
    void hergebruik(const std::shared_ptr<Beoordelingsdimensie>& dimensie);
    [[nodiscard]] bool verwijder(const OWEOnderdeel& onderdeel);
    [[nodiscard]] bool bevat(const OWEOnderdeel& onderdeel) const;
    [[nodiscard]] std::shared_ptr<OWEOnderdeel> zoekOnderdeel(const std::string& onderdeelId) const;
    [[nodiscard]] std::shared_ptr<Beoordelingsdimensie> zoekDimensie(const std::string& naam) const;
    [[nodiscard]] std::vector<std::shared_ptr<Beoordelingscriterium>>
    zoekCriteria(const std::vector<std::string>& codes) const;
    [[nodiscard]] std::vector<std::shared_ptr<Beoordelingscriterium>> geefCriteria() const;
    // Own and reused dimensies together, so the caller does not see the difference (K3).
    [[nodiscard]] std::vector<std::shared_ptr<Beoordelingsdimensie>> listDimensies() const;
    // Apart, because only the OWE of origin may change a dimensie (BR7).
    [[nodiscard]] const std::vector<std::shared_ptr<Beoordelingsdimensie>>& ownDimensies() const;
    [[nodiscard]] const std::vector<std::shared_ptr<Beoordelingsdimensie>>& reusedDimensies() const;

private:
    std::vector<std::shared_ptr<Beoordelingsdimensie>> dimensies_;
    std::vector<std::shared_ptr<Beoordelingsdimensie>> hergebruikt_;
};

} // namespace icde::domein

#endif // API_DOMEIN_RUBRIC_HPP
