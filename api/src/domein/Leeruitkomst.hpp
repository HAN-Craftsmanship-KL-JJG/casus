#ifndef API_DOMEIN_LEERUITKOMST_HPP
#define API_DOMEIN_LEERUITKOMST_HPP

#include <string>

#include "OWEOnderdeel.hpp"

namespace icde::domein {

class OWE;

class Leeruitkomst : public OWEOnderdeel {
public:
    Leeruitkomst(OnderdeelData data, int nummer, std::string omschrijving);

    void hergebruikIn(OWE& owe) override;
    [[nodiscard]] std::string kind() const override;
    [[nodiscard]] std::string title() const override;

    [[nodiscard]] int nummer() const;
    [[nodiscard]] const std::string& omschrijving() const;

private:
    int nummer_{};
    std::string omschrijving_;
};

} // namespace icde::domein

#endif // API_DOMEIN_LEERUITKOMST_HPP
