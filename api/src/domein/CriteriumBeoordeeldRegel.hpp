#ifndef API_DOMEIN_CRITERIUMBEOORDEELDREGEL_HPP
#define API_DOMEIN_CRITERIUMBEOORDEELDREGEL_HPP

#include <vector>

#include "Consistentieregel.hpp"
#include "Overtreding.hpp"

namespace icde::domein {

class OWE;

class CriteriumBeoordeeldRegel : public Consistentieregel {
public:
    [[nodiscard]] std::vector<Overtreding> controleer(const OWE& owe) const override;
};

} // namespace icde::domein

#endif // API_DOMEIN_CRITERIUMBEOORDEELDREGEL_HPP
