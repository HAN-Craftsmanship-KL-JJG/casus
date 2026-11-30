#pragma once

#include <string>

#include "OWERepository.hpp"

namespace icde::applicatie {

class DeelOnderdeelHandler {
public:
    explicit DeelOnderdeelHandler(domein::OWERepository& owes);
    void deel(const std::string& oweCode, const std::string& onderdeelId);

private:
    domein::OWERepository* owes_;
};

} // namespace icde::applicatie
