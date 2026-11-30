#include "DeelOnderdeelHandler.hpp"

#include <string>

#include "OWERepository.hpp"

namespace icde::applicatie {

DeelOnderdeelHandler::DeelOnderdeelHandler(domein::OWERepository& owes) : owes_(&owes) {}

void DeelOnderdeelHandler::deel(const std::string& /*oweCode*/,
                                const std::string& /*onderdeelId*/) {}

} // namespace icde::applicatie
