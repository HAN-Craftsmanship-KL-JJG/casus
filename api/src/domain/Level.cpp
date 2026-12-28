// Pattern: Domain Model, a score of a criterion with its text.

#include "Level.hpp"

#include <string>
#include <utility>

namespace icde::domain {

Level::Level(int score, std::string description)
    : score_(score), description_(std::move(description)) {}

int Level::score() const {
    return score_;
}

const std::string& Level::description() const {
    return description_;
}

} // namespace icde::domain
