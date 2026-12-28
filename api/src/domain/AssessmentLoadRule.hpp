#ifndef API_DOMAIN_ASSESSMENTLOADRULE_HPP
#define API_DOMAIN_ASSESSMENTLOADRULE_HPP

#include <vector>

#include "ConsistencyRule.hpp"
#include "Violation.hpp"

namespace icde::domain {

class CourseUnit;

class AssessmentLoadRule : public ConsistencyRule {
public:
    [[nodiscard]] std::vector<Violation> check(
        const CourseUnit& courseUnit
    ) const override;

private:
    int maximum_{3};
};

} // namespace icde::domain

#endif // API_DOMAIN_ASSESSMENTLOADRULE_HPP
