#ifndef API_DOMEIN_DOCUMENTOMZETTER_HPP
#define API_DOMEIN_DOCUMENTOMZETTER_HPP

#include <cstddef>
#include <string>
#include <vector>

#include "Bestandstype.hpp"

namespace icde::domein {

class Documentomzetter {
public:
    virtual ~Documentomzetter() = default;
    [[nodiscard]] virtual std::vector<std::byte> zetOm(const std::string& inhoud,
                                                       const std::string& opmaak,
                                                       Bestandstype bestandstype) const = 0;
};

} // namespace icde::domein

#endif // API_DOMEIN_DOCUMENTOMZETTER_HPP
