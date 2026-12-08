#pragma once

#include <memory>
#include <string>
#include <vector>

namespace icde::domein {

class Leeruitkomst;

class EVL {
public:
    [[nodiscard]] std::shared_ptr<Leeruitkomst>
    toevoegenLeeruitkomst(int nummer, const std::string& omschrijving);

private:
    std::string naam_;
    int studiepunten_{};
    std::vector<std::shared_ptr<Leeruitkomst>> leeruitkomsten_;
};

} // namespace icde::domein
