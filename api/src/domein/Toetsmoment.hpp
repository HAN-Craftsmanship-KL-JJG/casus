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
    // Throws when the startweek is after the deadlineweek (BR14).
    // The toetsmoment has both weeks, so it checks them (Information Expert, design choice S1).
    Toetsmoment(OnderdeelData data, std::string naam, SoortToetsmoment soort, int startweek,
                int deadlineweek, std::vector<std::shared_ptr<Beoordelingscriterium>> criteria);

    [[nodiscard]] std::shared_ptr<OWEOnderdeel> kopieerNaar(Planning& planning) override;
    void hergebruikIn(OWE& owe) override;
    [[nodiscard]] std::string kind() const override;
    [[nodiscard]] std::string title() const override;
    [[nodiscard]] bool beoordeelt(const Beoordelingscriterium& criterium) const;
    [[nodiscard]] bool omvat(int week) const;

    [[nodiscard]] const std::string& naam() const;
    [[nodiscard]] SoortToetsmoment soortToetsmoment() const;
    [[nodiscard]] int startweek() const;
    [[nodiscard]] int deadlineweek() const;
    [[nodiscard]] const std::vector<std::shared_ptr<Beoordelingscriterium>>& criteria() const;

private:
    std::string naam_;
    SoortToetsmoment soort_{};
    int startweek_{};
    int deadlineweek_{};
    std::vector<std::shared_ptr<Beoordelingscriterium>> criteria_;
};

} // namespace icde::domein

#endif // API_DOMEIN_TOETSMOMENT_HPP
