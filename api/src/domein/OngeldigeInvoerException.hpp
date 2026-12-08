#ifndef API_DOMEIN_ONGELDIGEINVOEREXCEPTION_HPP
#define API_DOMEIN_ONGELDIGEINVOEREXCEPTION_HPP

#include <stdexcept>

namespace icde::domein {

class OngeldigeInvoerException : public std::invalid_argument {
public:
    using std::invalid_argument::invalid_argument;
};

} // namespace icde::domein

#endif // API_DOMEIN_ONGELDIGEINVOEREXCEPTION_HPP
