#include "Planning.hpp"

#include <algorithm>
#include <cstddef>
#include <memory>
#include <string>
#include <utility>
#include <vector>

#include "Beoordelingscriterium.hpp"
#include "Les.hpp"
#include "OWEOnderdeel.hpp"
#include "OngeldigeInvoerException.hpp"
#include "SoortToetsmoment.hpp"
#include "Toetsmoment.hpp"
#include "validation.hpp"

namespace icde::domein {

Planning::Planning(int aantalWeken, PlanningData data)
    : aantalWeken_(aantalWeken), lessen_(std::move(data.lessen)),
      toetsmomenten_(std::move(data.toetsmomenten)),
      hergebruikteLessen_(std::move(data.hergebruikteLessen)),
      hergebruikteToetsmomenten_(std::move(data.hergebruikteToetsmomenten)) {
    requirePositive("The number of weeks", aantalWeken);
}

// Planning makes the les, because it holds the lessen and knows the looptijd (Creator, K7).
std::shared_ptr<Les>
Planning::toevoegenLes(const std::string& naam, int onderwijsweek, const std::string& beschrijving,
                       const std::vector<std::shared_ptr<Beoordelingscriterium>>& criteria) {
    requireNotEmpty("The name of the lesson", naam);
    controleerWeek(onderwijsweek);
    auto les = std::make_shared<Les>(OnderdeelData{}, naam, onderwijsweek, beschrijving, criteria);
    lessen_.push_back(les);
    return les;
}

std::shared_ptr<Toetsmoment> Planning::toevoegenToetsmoment(
    const std::string& naam, SoortToetsmoment soort, int startweek, int deadlineweek,
    const std::vector<std::shared_ptr<Beoordelingscriterium>>& criteria) {
    requireNotEmpty("The name of the assessment", naam);
    controleerWeek(startweek);
    controleerWeek(deadlineweek);
    auto toetsmoment = std::make_shared<Toetsmoment>(OnderdeelData{}, naam, soort, startweek,
                                                     deadlineweek, criteria);
    toetsmomenten_.push_back(toetsmoment);
    return toetsmoment;
}

void Planning::hergebruik(const std::shared_ptr<Les>& les) {
    hergebruikteLessen_.push_back(les);
}

void Planning::hergebruik(const std::shared_ptr<Toetsmoment>& toetsmoment) {
    hergebruikteToetsmomenten_.push_back(toetsmoment);
}

bool Planning::verwijder(const OWEOnderdeel& onderdeel) {
    const auto match = [&onderdeel](const auto& item) { return item->isSameAs(onderdeel); };
    std::size_t deleted = 0;
    deleted += std::erase_if(lessen_, match);
    deleted += std::erase_if(toetsmomenten_, match);
    deleted += std::erase_if(hergebruikteLessen_, match);
    deleted += std::erase_if(hergebruikteToetsmomenten_, match);
    return deleted != 0;
}

bool Planning::bevat(const OWEOnderdeel& onderdeel) const {
    const auto match = [&onderdeel](const auto& item) { return item->isSameAs(onderdeel); };
    return std::ranges::any_of(lessen_, match) || std::ranges::any_of(toetsmomenten_, match) ||
           std::ranges::any_of(hergebruikteLessen_, match) ||
           std::ranges::any_of(hergebruikteToetsmomenten_, match);
}

std::shared_ptr<OWEOnderdeel> Planning::zoekOnderdeel(const std::string& onderdeelId) const {
    for (const auto& les : geefLessen()) {
        if (les->id() == onderdeelId) {
            return les;
        }
    }
    for (const auto& toetsmoment : geefToetsmomenten()) {
        if (toetsmoment->id() == onderdeelId) {
            return toetsmoment;
        }
    }
    return nullptr;
}

// Own and reused lessen together, so a consistentieregel does not see the difference (K3).
std::vector<std::shared_ptr<Les>> Planning::geefLessen() const {
    auto all = lessen_;
    all.insert(all.end(), hergebruikteLessen_.begin(), hergebruikteLessen_.end());
    return all;
}

std::vector<std::shared_ptr<Toetsmoment>> Planning::geefToetsmomenten() const {
    auto all = toetsmomenten_;
    all.insert(all.end(), hergebruikteToetsmomenten_.begin(), hergebruikteToetsmomenten_.end());
    return all;
}

void Planning::changeAantalWeken(int aantalWeken) {
    requirePositive("The number of weeks", aantalWeken);
    // Only the last week of each onderdeel matters: the first week is never later.
    int lastWeek = 0;
    for (const auto& les : lessen_) {
        lastWeek = std::max(lastWeek, les->onderwijsweek());
    }
    for (const auto& toetsmoment : toetsmomenten_) {
        lastWeek = std::max(lastWeek, toetsmoment->deadlineweek());
    }
    if (aantalWeken < lastWeek) {
        throw OngeldigeInvoerException{"The planning runs until week " + std::to_string(lastWeek) +
                                       ", so the number of weeks cannot be lower."};
    }
    aantalWeken_ = aantalWeken;
}

int Planning::aantalWeken() const {
    return aantalWeken_;
}

const std::vector<std::shared_ptr<Les>>& Planning::ownLessen() const {
    return lessen_;
}

const std::vector<std::shared_ptr<Toetsmoment>>& Planning::ownToetsmomenten() const {
    return toetsmomenten_;
}

const std::vector<std::shared_ptr<Les>>& Planning::hergebruikteLessen() const {
    return hergebruikteLessen_;
}

const std::vector<std::shared_ptr<Toetsmoment>>& Planning::hergebruikteToetsmomenten() const {
    return hergebruikteToetsmomenten_;
}

void Planning::controleerWeek(int week) const {
    if (week < 1 || week > aantalWeken_) {
        throw OngeldigeInvoerException{"Week " + std::to_string(week) +
                                       " is outside the duration of the course unit (week 1 to " +
                                       std::to_string(aantalWeken_) + ")."};
    }
}

} // namespace icde::domein
