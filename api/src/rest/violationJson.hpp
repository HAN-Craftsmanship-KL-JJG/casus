// Pattern: Data Transfer Object, made from the Domain Model.

#ifndef API_REST_VIOLATIONJSON_HPP
#define API_REST_VIOLATIONJSON_HPP

#include <json/value.h>

#include <vector>

#include "Violation.hpp"

namespace icde::rest {

// The violations as a list of objects with rule and message, for the check
// of UC05 and the warnings of UC04 and UC11.
[[nodiscard]] Json::Value makeViolations(
    const std::vector<domain::Violation>& violations
);

} // namespace icde::rest

#endif // API_REST_VIOLATIONJSON_HPP
