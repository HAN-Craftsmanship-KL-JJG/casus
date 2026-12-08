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
    // Mock output: shows that the layers build together. Remove it with the first use case.
    std::cout << "domein: Opleiding " << naam_ << " is created" << '\n' << std::flush;
}

const std::string& Opleiding::naam() const {
    return naam_;
}

// Unfinished instance operation from the class diagram.
// NOLINTNEXTLINE(readability-convert-member-functions-to-static)
std::shared_ptr<OWE> Opleiding::maakOWE(const std::string& /*code*/, const std::string& /*naam*/,
                                        int /*studiepunten*/, int /*aantalWeken*/,
                                        const std::string& /*evlNaam*/, int /*evlStudiepunten*/) {
    return {};
}

// Unfinished instance operation from the class diagram.
// NOLINTNEXTLINE(readability-convert-member-functions-to-static)
std::vector<Dekking> Opleiding::bepaalDekking() const {
    return {};
}

} // namespace icde::domein
