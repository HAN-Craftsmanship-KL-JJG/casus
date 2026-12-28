// Pattern: Service Layer, the first step of most handlers.

#include "findCourseUnit.hpp"

#include <string>

#include "CourseUnit.hpp"
#include "CourseUnitRepository.hpp"
#include "NotFoundException.hpp"

namespace icde::application {

domain::CourseUnitPtr findCourseUnit(
    const domain::CourseUnitRepository& courseUnits,
    const std::string& code
) {
    auto courseUnit = courseUnits.find(code);
    if (!courseUnit) {
        throw domain::NotFoundException{
            "The course unit " + code + " does not exist."
        };
    }
    return courseUnit;
}

} // namespace icde::application
