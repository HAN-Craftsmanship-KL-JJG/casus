#ifndef API_DOMEIN_SOORTDOCUMENT_HPP
#define API_DOMEIN_SOORTDOCUMENT_HPP

#include <cstdint>

namespace icde::domein {

enum class SoortDocument : std::uint8_t {
    OWE_BESCHRIJVING,
    EVL_BESCHRIJVING,
    TOETSPLANNING,
    BEOORDELINGSFORMULIER,
};

} // namespace icde::domein

#endif // API_DOMEIN_SOORTDOCUMENT_HPP
