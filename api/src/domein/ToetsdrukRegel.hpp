#ifndef API_DOMEIN_TOETSDRUKREGEL_HPP
#define API_DOMEIN_TOETSDRUKREGEL_HPP

#include <vector>

#include "Consistentieregel.hpp"
#include "Overtreding.hpp"

namespace icde::domein {

class OWE;

class ToetsdrukRegel : public Consistentieregel {
public:
    [[nodiscard]] std::vector<Overtreding> controleer(const OWE& owe) const override;

private:
    int maximum_{3};
};

} // namespace icde::domein

#endif // API_DOMEIN_TOETSDRUKREGEL_HPP
