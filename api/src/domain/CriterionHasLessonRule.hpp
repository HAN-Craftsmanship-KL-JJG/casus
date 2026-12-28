// Pattern: Strategy, the consistency rule for BR3 (K4).

#ifndef API_DOMAIN_CRITERIONHASLESSONRULE_HPP
#define API_DOMAIN_CRITERIONHASLESSONRULE_HPP

#include <vector>

#include "ConsistencyRule.hpp"
#include "Violation.hpp"

namespace icde::domain {

class CourseUnit;

class CriterionHasLessonRule : public ConsistencyRule {
public:
    [[nodiscard]] std::vector<Violation> check(
        const CourseUnit& courseUnit
    ) const override;
};

} // namespace icde::domain

#endif // API_DOMAIN_CRITERIONHASLESSONRULE_HPP
