#ifndef API_REST_COURSEUNITJSON_HPP
#define API_REST_COURSEUNITJSON_HPP

#include <json/value.h>

#include "OWE.hpp"
#include "OWEOnderdeel.hpp"

namespace icde::rest {

// The domain objects as JSON, in the form of openapi.yaml (Data Transfer Object).
// The contract has English names, and the class diagram has Dutch names.
// This file and the controllers are the only place that translates them.

// A course unit in a list, without its parts.
[[nodiscard]] Json::Value makeCourseUnitSummary(const domein::OWE& owe);

// A course unit with its own and its reused parts.
[[nodiscard]] Json::Value makeCourseUnit(const domein::OWE& owe);

// A part in the list of shared parts.
[[nodiscard]] Json::Value makeSharedPart(const domein::OWEOnderdeel& onderdeel);

} // namespace icde::rest

#endif // API_REST_COURSEUNITJSON_HPP
