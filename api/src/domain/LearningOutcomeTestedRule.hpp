// Pattern: Strategy, the consistency rule for BR1 (K4).

#ifndef API_DOMAIN_LEARNINGOUTCOMETESTEDRULE_HPP
#define API_DOMAIN_LEARNINGOUTCOMETESTEDRULE_HPP

#include <vector>

#include "ConsistencyRule.hpp"
#include "Violation.hpp"

namespace icde::domain {

class CourseUnit;

class LearningOutcomeTestedRule : public ConsistencyRule {
public:
    [[nodiscard]] std::vector<Violation> check(
        const CourseUnit& courseUnit
    ) const override;
};

} // namespace icde::domain

#endif // API_DOMAIN_LEARNINGOUTCOMETESTEDRULE_HPP
