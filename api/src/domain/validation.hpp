// Pattern: none, helper functions for the classes of the Domain Model.

#ifndef API_DOMAIN_VALIDATION_HPP
#define API_DOMAIN_VALIDATION_HPP

#include <string>

namespace icde::domain {

// The checks that several domain classes need, in one place
// (Don't Repeat Yourself).
// Each class calls them for its own data, so a handler needs no
// rules (design choice S1).
// They throw an InvalidInputException that names the field.
void requireNotEmpty(const char* field, const std::string& value);
// Not empty, and not longer than its column in the database
// (design choice K13).
void requireCode(const char* field, const std::string& value);
void requireName(const char* field, const std::string& value);
// At least 1, and not more than a column for a weight or score can hold.
void requirePositive(const char* field, int value);

} // namespace icde::domain

#endif // API_DOMAIN_VALIDATION_HPP
