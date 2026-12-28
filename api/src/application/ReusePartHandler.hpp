// Pattern: Service Layer and GRASP Controller, for UC07 (K1).

#ifndef API_APPLICATION_REUSEPARTHANDLER_HPP
#define API_APPLICATION_REUSEPARTHANDLER_HPP

#include <string>
#include <vector>

#include "CourseUnitPart.hpp"
#include "CourseUnitRepository.hpp"

namespace icde::application {

// Runs UC07: a course unit takes a shared part as a reference or as a
// copy (design choice K6).
class ReusePartHandler {
public:
    explicit ReusePartHandler(domain::CourseUnitRepository& courseUnits);

    [[nodiscard]] std::vector<domain::CourseUnitPartPtr> getSharedParts(
        const std::string& courseUnitCode
    ) const;

    void reusePart(
        const std::string& courseUnitCode,
        const std::string& partId
    );

    void copyPart(const std::string& courseUnitCode, const std::string& partId);

    // Removes the reference. The part stays in its own course unit (flow 1A).
    void removeReusedPart(
        const std::string& courseUnitCode,
        const std::string& partId
    );

private:
    [[nodiscard]] domain::CourseUnitPartPtr findShared(
        const std::string& partId
    ) const;

    domain::CourseUnitRepository* courseUnits_;
};

} // namespace icde::application

#endif // API_APPLICATION_REUSEPARTHANDLER_HPP
