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
    Les(OnderdeelData data, std::string naam, int onderwijsweek, std::string beschrijving,
        std::vector<std::shared_ptr<Beoordelingscriterium>> criteria);

    [[nodiscard]] std::shared_ptr<OWEOnderdeel> kopieerNaar(Planning& planning) override;
    void hergebruikIn(OWE& owe) override;
    [[nodiscard]] std::string kind() const override;
    [[nodiscard]] std::string title() const override;
    [[nodiscard]] bool heeftCriteria() const;
    [[nodiscard]] bool dekt(const Beoordelingscriterium& criterium) const;

    [[nodiscard]] const std::string& naam() const;
    [[nodiscard]] int onderwijsweek() const;
    [[nodiscard]] const std::string& beschrijving() const;
    [[nodiscard]] const std::vector<std::shared_ptr<Beoordelingscriterium>>& criteria() const;

private:
    std::string naam_;
    int onderwijsweek_{};
    std::string beschrijving_;
    std::vector<std::shared_ptr<Beoordelingscriterium>> criteria_;
};

} // namespace icde::domein

#endif // API_DOMEIN_LES_HPP
