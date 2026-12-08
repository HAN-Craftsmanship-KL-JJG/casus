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
    [[nodiscard]] bool betreft(const OWEOnderdeel& onderdeel) const;

private:
    std::string regel_;
    std::string melding_;
    std::vector<std::shared_ptr<OWEOnderdeel>> onderdelen_;
    std::shared_ptr<Beoordelingscriterium> criterium_;
};

} // namespace icde::domein

#endif // API_DOMEIN_OVERTREDING_HPP
