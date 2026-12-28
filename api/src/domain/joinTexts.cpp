// Pattern: none, a helper function for texts.

#include "joinTexts.hpp"

#include <string>
#include <vector>

namespace icde::domain {

std::string joinTexts(
    const std::vector<std::string>& texts,
    const char* separator
) {
    std::string joined;
    for (const auto& text : texts) {
        if (&text != &texts.front()) {
            joined += separator;
        }
        joined += text;
    }
    return joined;
}

} // namespace icde::domain
