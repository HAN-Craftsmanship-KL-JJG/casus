// Pattern: Service Layer and GRASP Controller, for UC09 (K1).

#include "SharePartHandler.hpp"

#include <string>

#include "CourseUnitPart.hpp"
#include "CourseUnitRepository.hpp"
#include "NotFoundException.hpp"
#include "findCourseUnit.hpp"

namespace icde::application {

SharePartHandler::SharePartHandler(domain::CourseUnitRepository& courseUnits)
    : courseUnits_(&courseUnits) {}

// The class diagram gives these parameters.
void SharePartHandler::share(
    // NOLINTNEXTLINE(bugprone-easily-swappable-parameters)
    const std::string& courseUnitCode,
    const std::string& partId
) {
    const auto courseUnit = findCourseUnit(*courseUnits_, courseUnitCode);
    const domain::CourseUnitPartPtr part = courseUnit->findPart(partId);
    if (!part) {
        throw domain::NotFoundException{
            "This course unit does not have this part."
        };
    }
    if (part->isShared()) {
        return;
    }
    part->share();
    // Only this field changes, as in K8.
    // The result does not matter: false means that someone else has shared it a
    // moment earlier, and then the goal of the user is reached as well.
    static_cast<void>(
        courseUnits_
            ->changeField(part->id(), "CourseUnitPart.shared", "false", "true")
    );
}

} // namespace icde::application
