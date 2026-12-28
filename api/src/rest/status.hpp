// Pattern: Data Transfer Object, the version of the API.

#ifndef API_REST_STATUS_HPP
#define API_REST_STATUS_HPP

#include <json/value.h>

namespace icde::rest {

// The answer of GET /api/status.
Json::Value makeStatus();

} // namespace icde::rest

#endif // API_REST_STATUS_HPP
