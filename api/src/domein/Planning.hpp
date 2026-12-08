#ifndef API_DOMEIN_PLANNING_HPP
#define API_DOMEIN_PLANNING_HPP

#include <memory>
#include <string>
#include <vector>

#include "SoortToetsmoment.hpp"

namespace icde::domein {

class Beoordelingscriterium;
class Les;
class OWEOnderdeel;
class Toetsmoment;

class Planning {
public:
    [[nodiscard]] std::shared_ptr<Les>
    toevoegenLes(const std::string& naam, int onderwijsweek, const std::string& beschrijving,
                 const std::vector<std::shared_ptr<Beoordelingscriterium>>& criteria);
    [[nodiscard]] std::shared_ptr<Toetsmoment>
    toevoegenToetsmoment(const std::string& naam, SoortToetsmoment soort, int startweek,
                         int deadlineweek,
                         const std::vector<std::shared_ptr<Beoordelingscriterium>>& criteria);
    void hergebruik(const std::shared_ptr<Les>& les);
    void hergebruik(const std::shared_ptr<Toetsmoment>& toetsmoment);
    [[nodiscard]] bool verwijder(const OWEOnderdeel& onderdeel);
    [[nodiscard]] bool bevat(const OWEOnderdeel& onderdeel) const;
    [[nodiscard]] std::shared_ptr<OWEOnderdeel> zoekOnderdeel(const std::string& onderdeelId) const;
    [[nodiscard]] std::vector<std::shared_ptr<Les>> geefLessen() const;
    [[nodiscard]] std::vector<std::shared_ptr<Toetsmoment>> geefToetsmomenten() const;

private:
    int aantalWeken_{};
    std::vector<std::shared_ptr<Les>> lessen_;
    std::vector<std::shared_ptr<Toetsmoment>> toetsmomenten_;
    std::vector<std::shared_ptr<Les>> hergebruikteLessen_;
    std::vector<std::shared_ptr<Toetsmoment>> hergebruikteToetsmomenten_;
    void controleerWeek(int week);
};

} // namespace icde::domein

#endif // API_DOMEIN_PLANNING_HPP
