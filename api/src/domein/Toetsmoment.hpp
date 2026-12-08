#ifndef API_DOMEIN_TOETSMOMENT_HPP
#define API_DOMEIN_TOETSMOMENT_HPP

#include <memory>
#include <string>
#include <vector>

#include "Kopieerbaar.hpp"
#include "OWEOnderdeel.hpp"
#include "SoortToetsmoment.hpp"

namespace icde::domein {

class Beoordelingscriterium;
class OWE;
class Planning;

class Toetsmoment : public OWEOnderdeel, public Kopieerbaar {
public:
    [[nodiscard]] std::shared_ptr<OWEOnderdeel> kopieerNaar(Planning& planning) override;
    void hergebruikIn(OWE& owe) override;
    [[nodiscard]] bool beoordeelt(const Beoordelingscriterium& criterium) const;
    [[nodiscard]] bool omvat(int week) const;

private:
    std::string naam_;
    SoortToetsmoment soort_{};
    int startweek_{};
    int deadlineweek_{};
    std::vector<std::shared_ptr<Beoordelingscriterium>> criteria_;
};

} // namespace icde::domein

#endif // API_DOMEIN_TOETSMOMENT_HPP
