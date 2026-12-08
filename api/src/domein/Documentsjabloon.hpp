#pragma once

#include <string>
#include <vector>

#include "SoortDocument.hpp"

namespace icde::domein {

class OWE;

class Documentsjabloon {
public:
    [[nodiscard]] std::vector<std::string>
    zoekOntbrekendeGegevens(const OWE& owe, const std::vector<std::string>& onderdelen) const;
    [[nodiscard]] std::string maakInhoud(const OWE& owe,
                                         const std::vector<std::string>& onderdelen) const;

private:
    std::string naam_;
    SoortDocument soortDocument_{};
    std::vector<std::string> onderdelen_;
    std::string opmaak_;
};

} // namespace icde::domein
