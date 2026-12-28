// Pattern: Data Transfer Object, made from the Domain Model.

#ifndef API_REST_DOCUMENTKINDJSON_HPP
#define API_REST_DOCUMENTKINDJSON_HPP

#include <json/value.h>

#include "DocumentKind.hpp"

namespace icde::rest {

// The names of the kinds of document in openapi.yaml, in one file, because
// UC06 writes them and UC10 reads them.
[[nodiscard]] Json::Value makeDocumentKind(domain::DocumentKind kind);

// Reads the field documentKind.
// Throws a BadMessageException when the contract does not have the name.
[[nodiscard]] domain::DocumentKind readDocumentKind(const Json::Value& message);

} // namespace icde::rest

#endif // API_REST_DOCUMENTKINDJSON_HPP
