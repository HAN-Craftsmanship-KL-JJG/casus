#ifndef API_DOMEIN_EVL_HPP
#define API_DOMEIN_EVL_HPP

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

#endif // API_DOMEIN_EVL_HPP
