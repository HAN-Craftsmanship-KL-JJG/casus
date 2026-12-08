#include "Dekking.hpp"

namespace icde::domein {

bool Dekking::isVolledig() const {
    return leeruitkomst_ && !criteria_.empty() && !toetsmomenten_.empty() && !lessen_.empty();
}

void Dekking::voegToe(const Dekking& /*andere*/) {}

} // namespace icde::domein
