#ifndef API_APPLICATIE_OPVRAGENDEKKINGHANDLER_HPP
#define API_APPLICATIE_OPVRAGENDEKKINGHANDLER_HPP

#include <string>
#include <vector>

#include "Dekking.hpp"
#include "Opleiding.hpp"
#include "OpleidingRepository.hpp"

namespace icde::applicatie {

class OpvragenDekkingHandler {
public:
    explicit OpvragenDekkingHandler(domein::OpleidingRepository& opleidingen);

    // The opleidingen to choose from in step 1 of UC08.
    [[nodiscard]] std::vector<domein::Opleiding> geefOpleidingen() const;
    [[nodiscard]] std::vector<domein::Dekking> geefDekking(const std::string& opleidingNaam) const;

private:
    domein::OpleidingRepository* opleidingen_;
};

} // namespace icde::applicatie

#endif // API_APPLICATIE_OPVRAGENDEKKINGHANDLER_HPP
