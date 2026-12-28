// Pattern: Service Layer and GRASP Controller, for UC05 (K1).
// Pattern: Strategy, this handler runs all rules (K4).

#ifndef API_APPLICATION_CHECKCONSISTENCYHANDLER_HPP
#define API_APPLICATION_CHECKCONSISTENCYHANDLER_HPP

#include <string>
#include <vector>

#include "ConsistencyRule.hpp"
#include "CourseUnitRepository.hpp"
#include "Violation.hpp"

namespace icde::application {

// Runs UC05. It knows only the interface ConsistencyRule, not
// which rules there are.
// So a new rule changes main.cpp and not this class (Strategy, Open
// Closed Principle, K4).
class CheckConsistencyHandler {
public:
    explicit CheckConsistencyHandler(
        domain::CourseUnitRepository& courseUnits,
        std::vector<const domain::ConsistencyRule*> rules
    );

    [[nodiscard]] std::vector<domain::Violation> check(
        const std::string& courseUnitCode
    ) const;

private:
    domain::CourseUnitRepository* courseUnits_;
    std::vector<const domain::ConsistencyRule*> rules_;
};

} // namespace icde::application

#endif // API_APPLICATION_CHECKCONSISTENCYHANDLER_HPP
