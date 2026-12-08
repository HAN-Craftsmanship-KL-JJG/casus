#ifndef API_DOMEIN_CONSISTENTIEREGEL_HPP
#define API_DOMEIN_CONSISTENTIEREGEL_HPP

#include <vector>

#include "Overtreding.hpp"

namespace icde::domein {

class OWE;

class Consistentieregel {
public:
    virtual ~Consistentieregel() = default;
    [[nodiscard]] virtual std::vector<Overtreding> controleer(const OWE& owe) const = 0;
};

} // namespace icde::domein

#endif // API_DOMEIN_CONSISTENTIEREGEL_HPP
