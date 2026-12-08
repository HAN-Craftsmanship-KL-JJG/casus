#ifndef API_DOMEIN_BEOORDELINGSCRITERIUM_HPP
#define API_DOMEIN_BEOORDELINGSCRITERIUM_HPP

#include <memory>
#include <string>
#include <vector>

namespace icde::domein {

class Leeruitkomst;
class Niveau;

class Beoordelingscriterium {
public:
    [[nodiscard]] bool toetst(const Leeruitkomst& leeruitkomst) const;

private:
    std::string code_;
    std::string naam_;
    int weging_{};
    int minimumscore_{};
    std::string uitleg_;
    std::vector<std::shared_ptr<Niveau>> niveaus_;
    std::vector<std::shared_ptr<Leeruitkomst>> leeruitkomsten_;
};

} // namespace icde::domein

#endif // API_DOMEIN_BEOORDELINGSCRITERIUM_HPP
