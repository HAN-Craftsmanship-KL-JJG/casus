#include "Beoordelingsdimensie.hpp"

#include <map>
#include <memory>
#include <string>
#include <utility>
#include <vector>

#include "Beoordelingscriterium.hpp"
#include "Leeruitkomst.hpp"
#include "OWE.hpp"
#include "OWEOnderdeel.hpp"
#include "Rubric.hpp"

namespace icde::domein {

Beoordelingsdimensie::Beoordelingsdimensie(
    OnderdeelData data, std::string naam,
    std::vector<std::shared_ptr<Beoordelingscriterium>> criteria)
    : OWEOnderdeel(std::move(data)), naam_(std::move(naam)), criteria_(std::move(criteria)) {}

void Beoordelingsdimensie::hergebruikIn(OWE& owe) {
    owe.rubric().hergebruik(std::static_pointer_cast<Beoordelingsdimensie>(shared_from_this()));
}

std::string Beoordelingsdimensie::kind() const {
    return "DIMENSION";
}

std::string Beoordelingsdimensie::title() const {
    return naam_;
}

const std::string& Beoordelingsdimensie::naam() const {
    return naam_;
}

const std::vector<std::shared_ptr<Beoordelingscriterium>>& Beoordelingsdimensie::criteria() const {
    return criteria_;
}

// Unfinished instance operation from the class diagram.
// NOLINTNEXTLINE(readability-convert-member-functions-to-static)
std::shared_ptr<Beoordelingscriterium> Beoordelingsdimensie::toevoegenCriterium(
    const std::string& /*code*/, const std::string& /*naam*/, int /*weging*/, int /*minimumscore*/,
    const std::string& /*uitleg*/, const std::map<int, std::string>& /*niveaus*/,
    const std::vector<std::shared_ptr<Leeruitkomst>>& /*leeruitkomsten*/) {
    return {};
}

void Beoordelingsdimensie::verwijderCriterium(const std::string& /*code*/) {}

} // namespace icde::domein
