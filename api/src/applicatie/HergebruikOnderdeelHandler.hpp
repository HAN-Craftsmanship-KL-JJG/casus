#pragma once

#include <memory>
#include <string>
#include <vector>

#include "OWERepository.hpp"

namespace icde::domein {
class OWEOnderdeel;
} // namespace icde::domein

namespace icde::applicatie {

class HergebruikOnderdeelHandler {
public:
    explicit HergebruikOnderdeelHandler(domein::OWERepository& owes);
    [[nodiscard]] std::vector<std::shared_ptr<domein::OWEOnderdeel>>
    geefGedeeldeOnderdelen(const std::string& oweCode) const;
    void opnemenOnderdeel(const std::string& oweCode, const std::string& onderdeelId);
    void opnemenKopie(const std::string& oweCode, const std::string& onderdeelId);

private:
    domein::OWERepository* owes_;
};

} // namespace icde::applicatie
