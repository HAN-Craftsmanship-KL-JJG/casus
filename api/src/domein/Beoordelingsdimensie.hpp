#ifndef API_DOMEIN_BEOORDELINGSDIMENSIE_HPP
#define API_DOMEIN_BEOORDELINGSDIMENSIE_HPP

#include <map>
#include <memory>
#include <string>
#include <vector>

#include "OWEOnderdeel.hpp"

namespace icde::domein {

class Beoordelingscriterium;
class Leeruitkomst;
class OWE;

class Beoordelingsdimensie : public OWEOnderdeel {
public:
    Beoordelingsdimensie(OnderdeelData data, std::string naam,
                         std::vector<std::shared_ptr<Beoordelingscriterium>> criteria);

    void hergebruikIn(OWE& owe) override;
    [[nodiscard]] std::string kind() const override;
    [[nodiscard]] std::string title() const override;
    [[nodiscard]] std::shared_ptr<Beoordelingscriterium>
    toevoegenCriterium(const std::string& code, const std::string& naam, int weging,
                       int minimumscore, const std::string& uitleg,
                       const std::map<int, std::string>& niveaus,
                       const std::vector<std::shared_ptr<Leeruitkomst>>& leeruitkomsten);
    void verwijderCriterium(const std::string& code);

    [[nodiscard]] const std::string& naam() const;
    [[nodiscard]] const std::vector<std::shared_ptr<Beoordelingscriterium>>& criteria() const;

private:
    std::string naam_;
    std::vector<std::shared_ptr<Beoordelingscriterium>> criteria_;
};

} // namespace icde::domein

#endif // API_DOMEIN_BEOORDELINGSDIMENSIE_HPP
