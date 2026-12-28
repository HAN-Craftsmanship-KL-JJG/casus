// Pattern: Strategy, the consistency rule for BR4 (K4).

#ifndef API_DOMAIN_CRITERIONASSESSEDRULE_HPP
#define API_DOMAIN_CRITERIONASSESSEDRULE_HPP

#include <vector>

#include "ConsistencyRule.hpp"
#include "Violation.hpp"

namespace icde::domain {

class CourseUnit;

class CriterionAssessedRule : public ConsistencyRule {
public:
    [[nodiscard]] std::vector<Violation> check(
        const CourseUnit& courseUnit
    ) const override;
};

} // namespace icde::domain

#endif // API_DOMAIN_CRITERIONASSESSEDRULE_HPP
