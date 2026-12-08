#ifndef API_DOMEIN_LES_HPP
#define API_DOMEIN_LES_HPP

#include <memory>
#include <string>
#include <vector>

#include "Kopieerbaar.hpp"
#include "OWEOnderdeel.hpp"

namespace icde::domein {

class Beoordelingscriterium;
class OWE;
class Planning;

class Les : public OWEOnderdeel, public Kopieerbaar {
public:
    [[nodiscard]] std::shared_ptr<OWEOnderdeel> kopieerNaar(Planning& planning) override;
    void hergebruikIn(OWE& owe) override;
    [[nodiscard]] bool heeftCriteria() const;
    [[nodiscard]] bool dekt(const Beoordelingscriterium& criterium) const;

private:
    std::string naam_;
    int onderwijsweek_{};
    std::string beschrijving_;
    std::vector<std::shared_ptr<Beoordelingscriterium>> criteria_;
};

} // namespace icde::domein

#endif // API_DOMEIN_LES_HPP
