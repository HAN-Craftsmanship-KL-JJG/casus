#include "findOWE.hpp"

#include <memory>
#include <string>

#include "NotFoundException.hpp"
#include "OWE.hpp"
#include "OWERepository.hpp"

namespace icde::applicatie {

std::shared_ptr<domein::OWE> findOWE(const domein::OWERepository& owes, const std::string& code) {
    auto owe = owes.zoek(code);
    if (!owe) {
        throw domein::NotFoundException{"The course unit " + code + " does not exist."};
    }
    return owe;
}

} // namespace icde::applicatie
