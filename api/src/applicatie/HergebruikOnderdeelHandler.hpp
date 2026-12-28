#ifndef API_APPLICATIE_HERGEBRUIKONDERDEELHANDLER_HPP
#define API_APPLICATIE_HERGEBRUIKONDERDEELHANDLER_HPP

#include <memory>
#include <string>
#include <vector>

#include "OWERepository.hpp"

namespace icde::domein {
class OWEOnderdeel;
} // namespace icde::domein

namespace icde::applicatie {

// Runs UC07: an OWE takes a shared onderdeel as a reference or as a copy (design choice K6).
class HergebruikOnderdeelHandler {
public:
    explicit HergebruikOnderdeelHandler(domein::OWERepository& owes);
    [[nodiscard]] std::vector<std::shared_ptr<domein::OWEOnderdeel>>
    geefGedeeldeOnderdelen(const std::string& oweCode) const;
    void opnemenOnderdeel(const std::string& oweCode, const std::string& onderdeelId);
    void opnemenKopie(const std::string& oweCode, const std::string& onderdeelId);

private:
    [[nodiscard]] std::shared_ptr<domein::OWEOnderdeel>
    findShared(const std::string& onderdeelId) const;
    domein::OWERepository* owes_;
};

} // namespace icde::applicatie

#endif // API_APPLICATIE_HERGEBRUIKONDERDEELHANDLER_HPP
