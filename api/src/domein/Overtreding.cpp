#include "Overtreding.hpp"

#include <algorithm>
#include <memory>
#include <string>
#include <utility>
#include <vector>

#include "Beoordelingscriterium.hpp"
#include "OWEOnderdeel.hpp"

namespace icde::domein {

Overtreding::Overtreding(std::string regel, std::vector<std::shared_ptr<OWEOnderdeel>> onderdelen,
                         std::string melding, std::shared_ptr<Beoordelingscriterium> criterium)
    : regel_(std::move(regel)), melding_(std::move(melding)), onderdelen_(std::move(onderdelen)),
      criterium_(std::move(criterium)) {}

bool Overtreding::betreft(const OWEOnderdeel& onderdeel) const {
    return std::ranges::any_of(
        onderdelen_, [&onderdeel](const auto& item) { return item->isSameAs(onderdeel); });
}

const std::string& Overtreding::regel() const {
    return regel_;
}

const std::string& Overtreding::melding() const {
    return melding_;
}

const std::vector<std::shared_ptr<OWEOnderdeel>>& Overtreding::onderdelen() const {
    return onderdelen_;
}

const std::shared_ptr<Beoordelingscriterium>& Overtreding::criterium() const {
    return criterium_;
}

} // namespace icde::domein
