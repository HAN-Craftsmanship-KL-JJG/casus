#include "Dekking.hpp"

namespace icde::domein {

// Instance operation from the class diagram.
// Remove this guard when its use case adds stateful behavior.
// NOLINTBEGIN(readability-convert-member-functions-to-static)
bool Dekking::isVolledig() const {
    return {};
}
// NOLINTEND(readability-convert-member-functions-to-static)

void Dekking::voegToe(const Dekking& /*andere*/) {}

} // namespace icde::domein
