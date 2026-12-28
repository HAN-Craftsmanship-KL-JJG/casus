// Pattern: Strategy, the interface of all consistency rules (K4).

#ifndef API_DOMAIN_CONSISTENCYRULE_HPP
#define API_DOMAIN_CONSISTENCYRULE_HPP

#include <vector>

#include "Violation.hpp"

namespace icde::domain {

class CourseUnit;

// One consistency rule of a course unit (Strategy, design choice K4).
// A new rule is a new class, and no existing class changes
// (Open Closed Principle).
class ConsistencyRule {
public:
    virtual ~ConsistencyRule() = default;

    [[nodiscard]] virtual std::vector<Violation> check(
        const CourseUnit& courseUnit
    ) const = 0;
};

} // namespace icde::domain

#endif // API_DOMAIN_CONSISTENCYRULE_HPP
