#ifndef API_DOMEIN_BEOORDELINGSCRITERIUM_HPP
#define API_DOMEIN_BEOORDELINGSCRITERIUM_HPP

#include <memory>
#include <string>
#include <vector>

namespace icde::domein {

class Leeruitkomst;
class Niveau;

// The fields of a criterium.
// A struct instead of eight constructor parameters: the caller names each field, so two texts or
// two numbers cannot swap places without anyone noticing.
struct CriteriumData {
    std::string id;
    std::string code;
    std::string naam;
    int weging{};
    int minimumscore{};
    std::string uitleg;
    std::vector<std::shared_ptr<Niveau>> niveaus;
    std::vector<std::shared_ptr<Leeruitkomst>> leeruitkomsten;
};

class Beoordelingscriterium {
public:
    explicit Beoordelingscriterium(CriteriumData data);

    [[nodiscard]] bool toetst(const Leeruitkomst& leeruitkomst) const;

    [[nodiscard]] const std::string& id() const;
    [[nodiscard]] const std::string& code() const;
    [[nodiscard]] const std::string& naam() const;
    [[nodiscard]] int weging() const;
    [[nodiscard]] int minimumscore() const;
    [[nodiscard]] const std::string& uitleg() const;
    [[nodiscard]] const std::vector<std::shared_ptr<Niveau>>& niveaus() const;
    [[nodiscard]] const std::vector<std::shared_ptr<Leeruitkomst>>& leeruitkomsten() const;

private:
    std::string id_;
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
