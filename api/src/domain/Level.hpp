// Pattern: Domain Model, a score of a criterion with its text.

#ifndef API_DOMAIN_LEVEL_HPP
#define API_DOMAIN_LEVEL_HPP

#include <memory>
#include <string>

namespace icde::domain {

class Level {
public:
    Level(int score, std::string description);

    [[nodiscard]] int score() const;
    [[nodiscard]] const std::string& description() const;

private:
    int score_{};
    std::string description_;
};

// A short name, so a declaration fits on one line.
using LevelPtr = std::shared_ptr<Level>;

} // namespace icde::domain

#endif // API_DOMAIN_LEVEL_HPP
