// Pattern: Domain Model, the result of UC08.

#include "Coverage.hpp"

namespace icde::domain {

bool Coverage::isComplete() const {
    return learningOutcome_ && !criteria_.empty() && !assessments_.empty() &&
           !lessons_.empty();
}

void Coverage::merge(const Coverage& /*other*/) {}

} // namespace icde::domain
