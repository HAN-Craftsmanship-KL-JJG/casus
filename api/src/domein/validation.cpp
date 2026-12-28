#include "validation.hpp"

#include <string>

#include "OngeldigeInvoerException.hpp"

namespace icde::domein {

void requireNotEmpty(const char* field, const std::string& value) {
    // Only spaces also counts as empty, because the user sees nothing on the screen.
    if (value.find_first_not_of(" \t\r\n") == std::string::npos) {
        throw OngeldigeInvoerException{std::string{field} + " is empty."};
    }
}

void requirePositive(const char* field, int value) {
    if (value < 1) {
        throw OngeldigeInvoerException{std::string{field} + " must be at least 1."};
    }
}

} // namespace icde::domein
