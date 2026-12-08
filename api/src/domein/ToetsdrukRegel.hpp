#pragma once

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
