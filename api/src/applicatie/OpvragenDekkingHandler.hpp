#ifndef API_APPLICATIE_OPVRAGENDEKKINGHANDLER_HPP
#define API_APPLICATIE_OPVRAGENDEKKINGHANDLER_HPP

#include <string>
#include <vector>

#include "Dekking.hpp"
#include "OpleidingRepository.hpp"

namespace icde::applicatie {

class OpvragenDekkingHandler {
public:
    explicit OpvragenDekkingHandler(domein::OpleidingRepository& opleidingen);
    [[nodiscard]] std::vector<domein::Dekking> geefDekking(const std::string& opleidingNaam) const;

private:
    domein::OpleidingRepository* opleidingen_;
};

} // namespace icde::applicatie

#endif // API_APPLICATIE_OPVRAGENDEKKINGHANDLER_HPP
