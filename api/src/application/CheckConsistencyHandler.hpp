#ifndef API_APPLICATION_CHECKCONSISTENCYHANDLER_HPP
#define API_APPLICATION_CHECKCONSISTENCYHANDLER_HPP

#include <string>
#include <vector>

#include "ConsistencyRule.hpp"
#include "CourseUnitRepository.hpp"
#include "Violation.hpp"

namespace icde::application {

class CheckConsistencyHandler {
public:
    explicit CheckConsistencyHandler(domain::CourseUnitRepository& courseUnits,
                                     std::vector<const domain::ConsistencyRule*> rules);
    [[nodiscard]] std::vector<domain::Violation> check(const std::string& courseUnitCode) const;

private:
    domain::CourseUnitRepository* courseUnits_;
    std::vector<const domain::ConsistencyRule*> rules_;
};

} // namespace icde::application

#endif // API_APPLICATION_CHECKCONSISTENCYHANDLER_HPP
