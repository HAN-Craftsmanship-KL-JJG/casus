#include "Opleiding.hpp"

#include <memory>
#include <string>
#include <utility>
#include <vector>

#include "Dekking.hpp"
#include "EVL.hpp"
#include "OWE.hpp"
#include "Planning.hpp"
#include "Rubric.hpp"

namespace icde::domein {

Opleiding::Opleiding(std::string naam) : naam_(std::move(naam)) {}

const std::string& Opleiding::naam() const {
    return naam_;
}

// Opleiding makes the OWE, because it holds its OWEs (Creator, design choice K7).
// It asks for the first EVL too, so an OWE without an EVL cannot exist (BR8).
std::shared_ptr<OWE> Opleiding::maakOWE(const std::string& code, const std::string& naam,
                                        int studiepunten, int aantalWeken,
                                        const std::string& evlNaam, int evlStudiepunten) {
    auto owe = std::make_shared<OWE>(
        OWEData{
            .id = "",
            .code = code,
            .naam = naam,
            .opleidingNaam = naam_,
            .studiepunten = studiepunten,
        },
        std::vector<std::shared_ptr<EVL>>{std::make_shared<EVL>("", evlStudiepunten, evlNaam)},
        std::make_shared<Rubric>(), std::make_shared<Planning>(aantalWeken));
    owes_.push_back(owe);
    return owe;
}

// Unfinished instance operation from the class diagram.
// NOLINTNEXTLINE(readability-convert-member-functions-to-static)
std::vector<Dekking> Opleiding::bepaalDekking() const {
    return {};
}

} // namespace icde::domein
