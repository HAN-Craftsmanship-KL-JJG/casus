#pragma once

#include <cstdint>

namespace icde::domein {

enum class SoortDocument : std::uint8_t {
    OWE_BESCHRIJVING,
    EVL_BESCHRIJVING,
    TOETSPLANNING,
    BEOORDELINGSFORMULIER
};

} // namespace icde::domein
