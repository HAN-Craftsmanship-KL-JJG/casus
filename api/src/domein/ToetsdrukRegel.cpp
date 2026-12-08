#include "ToetsdrukRegel.hpp"

#include <vector>

#include "OWE.hpp"
#include "Overtreding.hpp"

namespace icde::domein {

std::vector<Overtreding> ToetsdrukRegel::controleer(const OWE& /*owe*/) const {
    return {};
}

} // namespace icde::domein
