// Pattern: none, helper functions for the classes of the Domain Model.

#include "validation.hpp"

#include <algorithm>
#include <cstddef>
#include <string>

#include "InvalidInputException.hpp"

namespace icde::domain {

namespace {

// The same maximums as the columns in db/migrations.
constexpr std::ptrdiff_t maximumCodeLength = 50;
constexpr std::ptrdiff_t maximumNameLength = 255;
constexpr int maximumNumber = 999'999;

// Counts characters, as PostgreSQL does.
// In UTF-8 a letter such as é has two bytes, and each byte after the
// first starts with the bits 10.
std::ptrdiff_t countCharacters(const std::string& text) {
    constexpr unsigned firstTwoBits = 0b1100'0000;
    constexpr unsigned laterByte = 0b1000'0000;
    return std::ranges::count_if(text, [](unsigned char byte) {
        return (byte & firstTwoBits) != laterByte;
    });
}

void requireMaximumLength(
    const char* field,
    const std::string& value,
    std::ptrdiff_t maximum
) {
    if (countCharacters(value) > maximum) {
        throw InvalidInputException{
            std::string{field} + " has at most " + std::to_string(maximum) +
            " characters."
        };
    }
}

} // namespace

void requireNotEmpty(const char* field, const std::string& value) {
    // Only spaces also counts as empty, because the user sees
    // nothing on the screen.
    if (value.find_first_not_of(" \t\r\n") == std::string::npos) {
        throw InvalidInputException{std::string{field} + " is empty."};
    }
}

void requireCode(const char* field, const std::string& value) {
    requireNotEmpty(field, value);
    requireMaximumLength(field, value, maximumCodeLength);
}

void requireName(const char* field, const std::string& value) {
    requireNotEmpty(field, value);
    requireMaximumLength(field, value, maximumNameLength);
}

void requirePositive(const char* field, int value) {
    if (value < 1) {
        throw InvalidInputException{
            std::string{field} + " must be at least 1."
        };
    }
    if (value > maximumNumber) {
        throw InvalidInputException{
            std::string{field} + " must be at most " +
            std::to_string(maximumNumber) + "."
        };
    }
}

} // namespace icde::domain
