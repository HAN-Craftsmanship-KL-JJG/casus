// Pattern: Domain Model, the result of a consistency rule (Strategy).

#ifndef API_DOMAIN_VIOLATION_HPP
#define API_DOMAIN_VIOLATION_HPP

#include <string>
#include <vector>

#include "CourseUnitPart.hpp"
#include "Criterion.hpp"

namespace icde::domain {

class Violation {
public:
    // A Violation knows its parts, so a handler can keep only
    // those of one part (S2).
    // A criterion is no CourseUnitPart, so BR3 and BR4 pass it apart.
    Violation(
        std::string rule,
        std::vector<CourseUnitPartPtr> parts,
        std::string message,
        CriterionPtr criterion = nullptr
    );

    [[nodiscard]] bool concerns(const CourseUnitPart& part) const;

    [[nodiscard]] const std::string& rule() const;
    [[nodiscard]] const std::string& message() const;
    [[nodiscard]] const std::vector<CourseUnitPartPtr>& parts() const;

    // Empty when the Violation is not about a criterion.
    [[nodiscard]] const CriterionPtr& criterion() const;

private:
    std::string rule_;
    std::string message_;
    std::vector<CourseUnitPartPtr> parts_;
    CriterionPtr criterion_;
};

} // namespace icde::domain

#endif // API_DOMAIN_VIOLATION_HPP
