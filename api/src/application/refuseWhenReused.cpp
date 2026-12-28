// Pattern: Service Layer, a step of the handlers that remove something.

#include "refuseWhenReused.hpp"

#include "CourseUnitPart.hpp"
#include "CourseUnitRepository.hpp"
#include "InvalidInputException.hpp"

namespace icde::application {

void refuseWhenReused(
    const domain::CourseUnitRepository& courseUnits,
    const domain::CourseUnitPart& part
) {
    if (courseUnits.isReused(part.id())) {
        throw domain::InvalidInputException{
            "Another course unit reuses \"" + part.title() + "\"."
        };
    }
}

} // namespace icde::application
