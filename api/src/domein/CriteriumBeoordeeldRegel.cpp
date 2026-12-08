#include "CriteriumBeoordeeldRegel.hpp"

#include <vector>

#include "OWE.hpp"
#include "Overtreding.hpp"

namespace icde::domein {

std::vector<Overtreding> CriteriumBeoordeeldRegel::controleer(const OWE& /*owe*/) const {
    return {};
}

} // namespace icde::domein
