#ifndef API_DOMEIN_OPLEIDING_HPP
#define API_DOMEIN_OPLEIDING_HPP

#include <memory>
#include <string>
#include <vector>

#include "Dekking.hpp"

namespace icde::domein {

class OWE;

class Opleiding {
public:
    explicit Opleiding(std::string naam);
    [[nodiscard]] const std::string& naam() const;
    [[nodiscard]] std::shared_ptr<OWE> maakOWE(const std::string& code, const std::string& naam,
                                               int studiepunten, int aantalWeken,
                                               const std::string& evlNaam, int evlStudiepunten);
    [[nodiscard]] std::vector<Dekking> bepaalDekking() const;

private:
    std::string naam_;
    std::vector<std::shared_ptr<OWE>> owes_;
};

} // namespace icde::domein

#endif // API_DOMEIN_OPLEIDING_HPP
