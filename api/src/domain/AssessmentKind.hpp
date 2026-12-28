// Pattern: Domain Model, the kinds of an assessment.

#ifndef API_DOMAIN_ASSESSMENTKIND_HPP
#define API_DOMAIN_ASSESSMENTKIND_HPP

#include <cstdint>

namespace icde::domain {

enum class AssessmentKind : std::uint8_t { TEST, ASSIGNMENT };

} // namespace icde::domain

#endif // API_DOMAIN_ASSESSMENTKIND_HPP
