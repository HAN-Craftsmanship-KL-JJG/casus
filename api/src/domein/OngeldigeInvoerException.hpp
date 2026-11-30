#pragma once

#include <stdexcept>

namespace icde::domein {

class OngeldigeInvoerException : public std::invalid_argument {
public:
    using std::invalid_argument::invalid_argument;
};

} // namespace icde::domein
