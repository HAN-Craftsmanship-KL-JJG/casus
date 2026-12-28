#ifndef API_DOMAIN_CONSISTENCYRULE_HPP
#define API_DOMAIN_CONSISTENCYRULE_HPP

#include <vector>

#include "Violation.hpp"

namespace icde::domain {

class CourseUnit;

class ConsistencyRule {
public:
    virtual ~ConsistencyRule() = default;

    [[nodiscard]] virtual std::vector<Violation> check(
        const CourseUnit& courseUnit
    ) const = 0;
};

} // namespace icde::domain

#endif // API_DOMAIN_CONSISTENCYRULE_HPP
