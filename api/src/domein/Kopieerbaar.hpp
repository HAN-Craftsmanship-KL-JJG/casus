#ifndef API_DOMEIN_KOPIEERBAAR_HPP
#define API_DOMEIN_KOPIEERBAAR_HPP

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

#endif // API_DOMEIN_KOPIEERBAAR_HPP
