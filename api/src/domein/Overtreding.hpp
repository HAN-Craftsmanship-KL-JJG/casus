#ifndef API_DOMEIN_OVERTREDING_HPP
#define API_DOMEIN_OVERTREDING_HPP

#include <memory>
#include <string>
#include <vector>

namespace icde::domein {

class Beoordelingscriterium;
class OWEOnderdeel;

class Overtreding {
public:
    // An Overtreding knows its onderdelen, so a handler can keep only those of one onderdeel (S2).
    // A criterium is no OWEOnderdeel, so BR3 and BR4 pass it apart.
    Overtreding(std::string regel, std::vector<std::shared_ptr<OWEOnderdeel>> onderdelen,
                std::string melding, std::shared_ptr<Beoordelingscriterium> criterium = nullptr);

    [[nodiscard]] bool betreft(const OWEOnderdeel& onderdeel) const;

    [[nodiscard]] const std::string& regel() const;
    [[nodiscard]] const std::string& melding() const;
    [[nodiscard]] const std::vector<std::shared_ptr<OWEOnderdeel>>& onderdelen() const;
    // Empty when the Overtreding is not about a criterium.
    [[nodiscard]] const std::shared_ptr<Beoordelingscriterium>& criterium() const;

private:
    std::string regel_;
    std::string melding_;
    std::vector<std::shared_ptr<OWEOnderdeel>> onderdelen_;
    std::shared_ptr<Beoordelingscriterium> criterium_;
};

} // namespace icde::domein

#endif // API_DOMEIN_OVERTREDING_HPP
