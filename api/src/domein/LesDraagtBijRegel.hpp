#ifndef API_DOMEIN_LESDRAAGTBIJREGEL_HPP
#define API_DOMEIN_LESDRAAGTBIJREGEL_HPP

#include <vector>

#include "Consistentieregel.hpp"
#include "Overtreding.hpp"

namespace icde::domein {

class OWE;

class LesDraagtBijRegel : public Consistentieregel {
public:
    [[nodiscard]] std::vector<Overtreding> controleer(const OWE& owe) const override;
};

} // namespace icde::domein

#endif // API_DOMEIN_LESDRAAGTBIJREGEL_HPP
