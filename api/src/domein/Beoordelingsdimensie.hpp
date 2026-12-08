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
    void hergebruikIn(OWE& owe) override;
    [[nodiscard]] std::shared_ptr<Beoordelingscriterium>
    toevoegenCriterium(const std::string& code, const std::string& naam, int weging,
                       int minimumscore, const std::string& uitleg,
                       const std::map<int, std::string>& niveaus,
                       const std::vector<std::shared_ptr<Leeruitkomst>>& leeruitkomsten);
    void verwijderCriterium(const std::string& code);

private:
    std::string naam_;
    std::vector<std::shared_ptr<Beoordelingscriterium>> criteria_;
};

} // namespace icde::domein

#endif // API_DOMEIN_BEOORDELINGSDIMENSIE_HPP
