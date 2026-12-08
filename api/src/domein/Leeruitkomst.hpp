#ifndef API_DOMEIN_LEERUITKOMST_HPP
#define API_DOMEIN_LEERUITKOMST_HPP

#include <string>

#include "OWEOnderdeel.hpp"

namespace icde::domein {

class OWE;

class Leeruitkomst : public OWEOnderdeel {
public:
    void hergebruikIn(OWE& owe) override;

private:
    int nummer_{};
    std::string omschrijving_;
};

} // namespace icde::domein

#endif // API_DOMEIN_LEERUITKOMST_HPP
