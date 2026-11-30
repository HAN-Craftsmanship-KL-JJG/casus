#pragma once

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
