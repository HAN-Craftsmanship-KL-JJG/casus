#ifndef API_APPLICATIE_FINDOWE_HPP
#define API_APPLICATIE_FINDOWE_HPP

#include <memory>
#include <string>

#include "OWE.hpp"
#include "OWERepository.hpp"

namespace icde::applicatie {

// The OWE with this code. Throws a NotFoundException when it does not exist.
// Every handler starts with this step, so it is in one place (Don't Repeat Yourself).
// It is not in the repository: there an unknown code is a normal answer, because maakOWE uses it to
// check that a code is free.
[[nodiscard]] std::shared_ptr<domein::OWE> findOWE(const domein::OWERepository& owes,
                                                   const std::string& code);

} // namespace icde::applicatie

#endif // API_APPLICATIE_FINDOWE_HPP
