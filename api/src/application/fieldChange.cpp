// Pattern: Service Layer, the steps of every handler that changes one field.

#include "fieldChange.hpp"

#include <charconv>
#include <memory>
#include <string>
#include <system_error>

#include "InvalidInputException.hpp"

namespace icde::application {

int toNumber(const std::string& value) {
    int number = 0;
    const char* const end = std::to_address(value.end());
    const auto [readUntil, error] =
        std::from_chars(std::to_address(value.begin()), end, number);
    if (error != std::errc{} || readUntil != end) {
        throw domain::InvalidInputException{
            "\"" + value + "\" is not a whole number."
        };
    }
    return number;
}

domain::InvalidInputException unknownField(const std::string& field) {
    return domain::InvalidInputException{
        "The field " + field + " cannot be changed."
    };
}

} // namespace icde::application
