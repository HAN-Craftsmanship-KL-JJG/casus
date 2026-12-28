#ifndef API_DOMEIN_NOTFOUNDEXCEPTION_HPP
#define API_DOMEIN_NOTFOUNDEXCEPTION_HPP

#include "OngeldigeInvoerException.hpp"

namespace icde::domein {

// The OWE or onderdeel that the user names does not exist.
// It is a kind of OngeldigeInvoerException, so code that handles invalid input also handles this
// (Liskov Substitution Principle).
// It has its own type, because rest answers 404 instead of 422.
class NotFoundException : public OngeldigeInvoerException {
public:
    using OngeldigeInvoerException::OngeldigeInvoerException;
};

} // namespace icde::domein

#endif // API_DOMEIN_NOTFOUNDEXCEPTION_HPP
