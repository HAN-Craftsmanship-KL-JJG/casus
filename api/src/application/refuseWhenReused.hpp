// Pattern: Service Layer, a step of the handlers that remove something.

#ifndef API_APPLICATION_REFUSEWHENREUSED_HPP
#define API_APPLICATION_REFUSEWHENREUSED_HPP

#include "CourseUnitPart.hpp"
#include "CourseUnitRepository.hpp"

namespace icde::application {

// Throws an InvalidInputException when another course unit reuses
// the part (BR13).
// The handler checks this and not the domain, because only the repository
// knows the other course units.
void refuseWhenReused(
    const domain::CourseUnitRepository& courseUnits,
    const domain::CourseUnitPart& part
);

} // namespace icde::application

#endif // API_APPLICATION_REFUSEWHENREUSED_HPP
