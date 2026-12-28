// Pattern: Service Layer and GRASP Controller, for UC09 (K1).

#ifndef API_APPLICATION_SHAREPARTHANDLER_HPP
#define API_APPLICATION_SHAREPARTHANDLER_HPP

#include <string>

#include "CourseUnitRepository.hpp"

namespace icde::application {

// Runs UC09. A handler of its own, because another actor uses it than the other
// handlers (Single Responsibility Principle, K1).
class SharePartHandler {
public:
    explicit SharePartHandler(domain::CourseUnitRepository& courseUnits);

    void share(const std::string& courseUnitCode, const std::string& partId);

private:
    domain::CourseUnitRepository* courseUnits_;
};

} // namespace icde::application

#endif // API_APPLICATION_SHAREPARTHANDLER_HPP
