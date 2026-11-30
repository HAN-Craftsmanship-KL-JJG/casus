#pragma once

#include <memory>

namespace icde::domein {

class OWEOnderdeel;
class Planning;

class Kopieerbaar {
public:
    virtual ~Kopieerbaar() = default;
    [[nodiscard]] virtual std::shared_ptr<OWEOnderdeel> kopieerNaar(Planning& planning) = 0;
};

} // namespace icde::domein
