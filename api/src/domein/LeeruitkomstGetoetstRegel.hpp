#ifndef API_DOMEIN_LEERUITKOMSTGETOETSTREGEL_HPP
#define API_DOMEIN_LEERUITKOMSTGETOETSTREGEL_HPP

#include <vector>

#include "Consistentieregel.hpp"
#include "Overtreding.hpp"

namespace icde::domein {

class OWE;

class LeeruitkomstGetoetstRegel : public Consistentieregel {
public:
    [[nodiscard]] std::vector<Overtreding> controleer(const OWE& owe) const override;
};

} // namespace icde::domein

#endif // API_DOMEIN_LEERUITKOMSTGETOETSTREGEL_HPP
