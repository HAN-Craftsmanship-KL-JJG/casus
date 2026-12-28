// Pattern: Service Layer, the steps of every handler that changes one field.

#ifndef API_APPLICATION_FIELDCHANGE_HPP
#define API_APPLICATION_FIELDCHANGE_HPP

#include <string>

#include "InvalidInputException.hpp"

namespace icde::application {

// changeField takes every value as text, so one operation
// works for every field (K8).
// The domain wants a number for a number field, and this makes one.
[[nodiscard]] int toNumber(const std::string& value);

// The refusal of a field that does not exist or that nobody may change.
[[nodiscard]] domain::InvalidInputException unknownField(
    const std::string& field
);

} // namespace icde::application

#endif // API_APPLICATION_FIELDCHANGE_HPP
