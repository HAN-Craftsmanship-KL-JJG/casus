// Pattern: Domain Model, the kinds of a document.

#ifndef API_DOMAIN_DOCUMENTKIND_HPP
#define API_DOMAIN_DOCUMENTKIND_HPP

#include <cstdint>

namespace icde::domain {

enum class DocumentKind : std::uint8_t {
    COURSE_UNIT_DESCRIPTION,
    OUTCOME_UNIT_DESCRIPTION,
    ASSESSMENT_PLAN,
    ASSESSMENT_FORM,
};

} // namespace icde::domain

#endif // API_DOMAIN_DOCUMENTKIND_HPP
