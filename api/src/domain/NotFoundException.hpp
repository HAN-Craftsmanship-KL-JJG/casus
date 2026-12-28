// Pattern: Domain Model, the refusal of an unknown object.

#ifndef API_DOMAIN_NOTFOUNDEXCEPTION_HPP
#define API_DOMAIN_NOTFOUNDEXCEPTION_HPP

#include "InvalidInputException.hpp"

namespace icde::domain {

// The course unit or part that the user names does not exist.
// It is a kind of InvalidInputException, so code that handles invalid input
// also handles this (Liskov Substitution Principle).
// It has its own type, because rest answers 404 instead of 422.
class NotFoundException : public InvalidInputException {
public:
    using InvalidInputException::InvalidInputException;
};

} // namespace icde::domain

#endif // API_DOMAIN_NOTFOUNDEXCEPTION_HPP
