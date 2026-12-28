#ifndef API_DOMEIN_CONSISTENTIEREGEL_HPP
#define API_DOMEIN_CONSISTENTIEREGEL_HPP

#include <vector>

#include "Overtreding.hpp"

namespace icde::domein {

class OWE;

// One consistency rule of an OWE (Strategy, design choice K4).
// Each rule is its own class, so a new rule is a new class and no existing class changes
// (Open Closed Principle).
class Consistentieregel {
public:
    virtual ~Consistentieregel() = default;
    [[nodiscard]] virtual std::vector<Overtreding> controleer(const OWE& owe) const = 0;
};

} // namespace icde::domein

#endif // API_DOMEIN_CONSISTENTIEREGEL_HPP
