#ifndef API_DOMAIN_LEVEL_HPP
#define API_DOMAIN_LEVEL_HPP

#include <memory>
#include <string>

namespace icde::domain {

class Level {
private:
    int score_{};
    std::string description_;
};

// A short name, so a declaration fits on one line.
using LevelPtr = std::shared_ptr<Level>;

} // namespace icde::domain

#endif // API_DOMAIN_LEVEL_HPP
