#ifndef API_DOMEIN_EVL_HPP
#define API_DOMEIN_EVL_HPP

#include <memory>
#include <string>
#include <vector>

namespace icde::domein {

class Leeruitkomst;

class EVL {
public:
    // The id is empty for a new EVL, see OnderdeelData.
    EVL(std::string evlId, int studiepunten, const std::string& naam,
        std::vector<std::shared_ptr<Leeruitkomst>> leeruitkomsten = {});

    [[nodiscard]] std::shared_ptr<Leeruitkomst>
    toevoegenLeeruitkomst(int nummer, const std::string& omschrijving);

    [[nodiscard]] const std::string& id() const;
    [[nodiscard]] const std::string& naam() const;
    [[nodiscard]] int studiepunten() const;
    [[nodiscard]] const std::vector<std::shared_ptr<Leeruitkomst>>& leeruitkomsten() const;

private:
    std::string id_;
    std::string naam_;
    int studiepunten_{};
    std::vector<std::shared_ptr<Leeruitkomst>> leeruitkomsten_;
};

} // namespace icde::domein

#endif // API_DOMEIN_EVL_HPP
