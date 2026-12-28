// Pattern: Data Transfer Object, made from the Domain Model.

#ifndef API_REST_COURSEUNITJSON_HPP
#define API_REST_COURSEUNITJSON_HPP

#include <json/value.h>

#include "CourseUnit.hpp"
#include "CourseUnitPart.hpp"

namespace icde::rest {

// The domain objects as JSON, in the form of openapi.yaml
// (Data Transfer Object).
// The domain classes do not know JSON, so the contract can change without them.

// A course unit in a list, without its parts.
[[nodiscard]] Json::Value makeCourseUnitSummary(
    const domain::CourseUnit& courseUnit
);

// A course unit with its own and its reused parts.
[[nodiscard]] Json::Value makeCourseUnit(const domain::CourseUnit& courseUnit);

// A part in the list of shared parts.
[[nodiscard]] Json::Value makeSharedPart(const domain::CourseUnitPart& part);

} // namespace icde::rest

#endif // API_REST_COURSEUNITJSON_HPP
