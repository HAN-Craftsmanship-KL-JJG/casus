// Pattern: Strategy, the consistency rule for BR5 (K4).

#ifndef API_DOMAIN_ASSESSMENTLOADRULE_HPP
#define API_DOMAIN_ASSESSMENTLOADRULE_HPP

#include <vector>

#include "ConsistencyRule.hpp"
#include "Violation.hpp"

namespace icde::domain {

class CourseUnit;

class AssessmentLoadRule : public ConsistencyRule {
public:
    // The maximum is a parameter, so another limit needs no new
    // class (design choice K4).
    explicit AssessmentLoadRule(int maximum = 3);

    [[nodiscard]] std::vector<Violation> check(
        const CourseUnit& courseUnit
    ) const override;

private:
    int maximum_;
};

} // namespace icde::domain

#endif // API_DOMAIN_ASSESSMENTLOADRULE_HPP
