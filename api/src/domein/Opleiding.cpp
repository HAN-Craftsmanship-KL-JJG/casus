#include "Opleiding.hpp"

#include <iostream>
#include <memory>
#include <string>
#include <utility>
#include <vector>

#include "Dekking.hpp"
#include "OWE.hpp"

namespace icde::domein {

Opleiding::Opleiding(std::string naam) : naam_(std::move(naam)) {
    std::cout << "domein: Opleiding " << naam_ << " is created" << '\n' << std::flush;
}

const std::string& Opleiding::naam() const {
    return naam_;
}

// Instance operation from the class diagram.
// Remove this guard when its use case adds stateful behavior.
// NOLINTBEGIN(readability-convert-member-functions-to-static)
std::shared_ptr<OWE> Opleiding::maakOWE(const std::string& /*code*/, const std::string& /*naam*/,
                                        int /*studiepunten*/, int /*aantalWeken*/,
                                        const std::string& /*evlNaam*/, int /*evlStudiepunten*/) {
    return {};
}
// NOLINTEND(readability-convert-member-functions-to-static)

// Instance operation from the class diagram.
// Remove this guard when its use case adds stateful behavior.
// NOLINTBEGIN(readability-convert-member-functions-to-static)
std::vector<Dekking> Opleiding::bepaalDekking() const {
    return {};
}
// NOLINTEND(readability-convert-member-functions-to-static)

} // namespace icde::domein
