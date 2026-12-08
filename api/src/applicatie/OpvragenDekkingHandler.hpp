#pragma once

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
