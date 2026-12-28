#ifndef API_DOMAIN_LEVEL_HPP
#define API_DOMAIN_LEVEL_HPP

#include <string>

namespace icde::domain {

class Level {
private:
    int score_{};
    std::string description_;
};

} // namespace icde::domain

#endif // API_DOMAIN_LEVEL_HPP
