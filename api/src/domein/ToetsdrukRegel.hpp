#ifndef API_DOMEIN_TOETSDRUKREGEL_HPP
#define API_DOMEIN_TOETSDRUKREGEL_HPP

#include <vector>

#include "Consistentieregel.hpp"
#include "Overtreding.hpp"

namespace icde::domein {

class OWE;

class ToetsdrukRegel : public Consistentieregel {
public:
    // The maximum is a parameter, so another limit needs no new class (design choice K4).
    explicit ToetsdrukRegel(int maximum = 3);
    [[nodiscard]] std::vector<Overtreding> controleer(const OWE& owe) const override;

private:
    int maximum_;
};

} // namespace icde::domein

#endif // API_DOMEIN_TOETSDRUKREGEL_HPP
