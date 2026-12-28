#ifndef API_DOMEIN_VALIDATION_HPP
#define API_DOMEIN_VALIDATION_HPP

#include <string>

namespace icde::domein {

// The checks that several domain classes need, in one place (Don't Repeat Yourself).
// Each class calls them for its own data, so a handler needs no rules (design choice S1).
// They throw an OngeldigeInvoerException that names the field.
void requireNotEmpty(const char* field, const std::string& value);
void requirePositive(const char* field, int value);

} // namespace icde::domein

#endif // API_DOMEIN_VALIDATION_HPP
