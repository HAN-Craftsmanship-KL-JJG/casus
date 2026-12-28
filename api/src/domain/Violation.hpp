#ifndef API_DOMAIN_VIOLATION_HPP
#define API_DOMAIN_VIOLATION_HPP

#include <string>
#include <vector>

#include "CourseUnitPart.hpp"
#include "Criterion.hpp"

namespace icde::domain {

class Violation {
public:
    [[nodiscard]] bool concerns(const CourseUnitPart& part) const;

private:
    std::string rule_;
    std::string message_;
    std::vector<CourseUnitPartPtr> parts_;
    CriterionPtr criterion_;
};

} // namespace icde::domain

#endif // API_DOMAIN_VIOLATION_HPP
