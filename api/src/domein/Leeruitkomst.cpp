#include "Leeruitkomst.hpp"

#include <memory>
#include <string>
#include <utility>

#include "OWE.hpp"
#include "OWEOnderdeel.hpp"

namespace icde::domein {

Leeruitkomst::Leeruitkomst(OnderdeelData data, int nummer, std::string omschrijving)
    : OWEOnderdeel(std::move(data)), nummer_(nummer), omschrijving_(std::move(omschrijving)) {}

void Leeruitkomst::hergebruikIn(OWE& owe) {
    owe.hergebruik(std::static_pointer_cast<Leeruitkomst>(shared_from_this()));
}

std::string Leeruitkomst::kind() const {
    return "LEARNING_OUTCOME";
}

std::string Leeruitkomst::title() const {
    return omschrijving_;
}

int Leeruitkomst::nummer() const {
    return nummer_;
}

const std::string& Leeruitkomst::omschrijving() const {
    return omschrijving_;
}

} // namespace icde::domein
