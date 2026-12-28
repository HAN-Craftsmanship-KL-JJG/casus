// Pattern: Strategy, the consistency rule for BR2 (K4).

#ifndef API_DOMAIN_LESSONCONTRIBUTESRULE_HPP
#define API_DOMAIN_LESSONCONTRIBUTESRULE_HPP

#include <vector>

#include "ConsistencyRule.hpp"
#include "Violation.hpp"

namespace icde::domain {

class CourseUnit;

class LessonContributesRule : public ConsistencyRule {
public:
    [[nodiscard]] std::vector<Violation> check(
        const CourseUnit& courseUnit
    ) const override;
};

} // namespace icde::domain

#endif // API_DOMAIN_LESSONCONTRIBUTESRULE_HPP
