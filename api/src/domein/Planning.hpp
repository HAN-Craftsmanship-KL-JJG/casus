#ifndef API_DOMEIN_PLANNING_HPP
#define API_DOMEIN_PLANNING_HPP

#include <memory>
#include <string>
#include <vector>

#include "SoortToetsmoment.hpp"

namespace icde::domein {

class Les;
class Toetsmoment;

// The lists of a planning, for the repository that loads them.
// A struct, because two lists of the same type are easy to swap as parameters.
struct PlanningData {
    std::vector<std::shared_ptr<Les>> lessen;
    std::vector<std::shared_ptr<Toetsmoment>> toetsmomenten;
    std::vector<std::shared_ptr<Les>> hergebruikteLessen;
    std::vector<std::shared_ptr<Toetsmoment>> hergebruikteToetsmomenten;
};

class Beoordelingscriterium;
class OWEOnderdeel;

class Planning {
public:
    explicit Planning(int aantalWeken, PlanningData data = {});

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

    // Refuses a shorter looptijd when an own les or toetsmoment falls outside it (BR11, BR14).
    void changeAantalWeken(int aantalWeken);

    [[nodiscard]] int aantalWeken() const;
    // Own and reused apart, because only the OWE of origin may change an onderdeel (BR7).
    [[nodiscard]] const std::vector<std::shared_ptr<Les>>& ownLessen() const;
    [[nodiscard]] const std::vector<std::shared_ptr<Toetsmoment>>& ownToetsmomenten() const;
    [[nodiscard]] const std::vector<std::shared_ptr<Les>>& hergebruikteLessen() const;
    [[nodiscard]] const std::vector<std::shared_ptr<Toetsmoment>>&
    hergebruikteToetsmomenten() const;

private:
    int aantalWeken_{};
    std::vector<std::shared_ptr<Les>> lessen_;
    std::vector<std::shared_ptr<Toetsmoment>> toetsmomenten_;
    std::vector<std::shared_ptr<Les>> hergebruikteLessen_;
    std::vector<std::shared_ptr<Toetsmoment>> hergebruikteToetsmomenten_;
    void controleerWeek(int week) const;
};

} // namespace icde::domein

#endif // API_DOMEIN_PLANNING_HPP
