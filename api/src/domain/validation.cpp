// Pattern: none, helper functions for the classes of the Domain Model.

#include "validation.hpp"

#include <string>

#include "InvalidInputException.hpp"

namespace icde::domain {

void requireNotEmpty(const char* field, const std::string& value) {
    // Only spaces also counts as empty, because the user sees
    // nothing on the screen.
    if (value.find_first_not_of(" \t\r\n") == std::string::npos) {
        throw InvalidInputException{std::string{field} + " is empty."};
    }
}

void requirePositive(const char* field, int value) {
    if (value < 1) {
        throw InvalidInputException{
            std::string{field} + " must be at least 1."
        };
    }
}

} // namespace icde::domain
