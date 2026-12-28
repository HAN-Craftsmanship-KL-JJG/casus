#include "Niveau.hpp"

#include <string>
#include <utility>

namespace icde::domein {

Niveau::Niveau(int score, std::string beschrijving)
    : score_(score), beschrijving_(std::move(beschrijving)) {}

int Niveau::score() const {
    return score_;
}

const std::string& Niveau::beschrijving() const {
    return beschrijving_;
}

} // namespace icde::domein
