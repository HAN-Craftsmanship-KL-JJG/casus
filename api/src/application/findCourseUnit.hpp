// Pattern: Service Layer, the first step of most handlers.

#ifndef API_APPLICATION_FINDCOURSEUNIT_HPP
#define API_APPLICATION_FINDCOURSEUNIT_HPP

#include <string>

#include "CourseUnit.hpp"
#include "CourseUnitRepository.hpp"

namespace icde::application {

// The course unit with this code. Throws a NotFoundException
// when it does not exist.
// Every handler starts with this step, so it is in one place
// (Don't Repeat Yourself).
// It is not in the repository: there an unknown code is a normal answer,
// because createCourseUnit uses it to check that a code is free.
[[nodiscard]] domain::CourseUnitPtr findCourseUnit(
    const domain::CourseUnitRepository& courseUnits,
    const std::string& code
);

} // namespace icde::application

#endif // API_APPLICATION_FINDCOURSEUNIT_HPP
