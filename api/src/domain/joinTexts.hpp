// Pattern: none, a helper function for texts.

#ifndef API_DOMAIN_JOINTEXTS_HPP
#define API_DOMAIN_JOINTEXTS_HPP

#include <string>
#include <vector>

namespace icde::domain {

// One text with the separator between the texts, such as "a, b, c".
[[nodiscard]] std::string joinTexts(
    const std::vector<std::string>& texts,
    const char* separator
);

} // namespace icde::domain

#endif // API_DOMAIN_JOINTEXTS_HPP
