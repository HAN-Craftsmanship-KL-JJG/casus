// Pattern: Domain Model, the refusal of a value that breaks a rule.

#ifndef API_DOMAIN_INVALIDINPUTEXCEPTION_HPP
#define API_DOMAIN_INVALIDINPUTEXCEPTION_HPP

#include <stdexcept>

namespace icde::domain {

class InvalidInputException : public std::invalid_argument {
public:
    using std::invalid_argument::invalid_argument;
};

} // namespace icde::domain

#endif // API_DOMAIN_INVALIDINPUTEXCEPTION_HPP
