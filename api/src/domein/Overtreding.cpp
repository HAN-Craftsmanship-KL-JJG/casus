#include "Overtreding.hpp"

#include <algorithm>

#include "OWEOnderdeel.hpp"

namespace icde::domein {

bool Overtreding::betreft(const OWEOnderdeel& onderdeel) const {
    return std::ranges::any_of(onderdelen_,
                               [&onderdeel](const auto& item) { return item.get() == &onderdeel; });
}

} // namespace icde::domein
