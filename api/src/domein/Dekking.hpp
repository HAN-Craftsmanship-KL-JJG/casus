#ifndef API_DOMEIN_DEKKING_HPP
#define API_DOMEIN_DEKKING_HPP

#include <memory>
#include <vector>

namespace icde::domein {

class Beoordelingscriterium;
class Leeruitkomst;
class Les;
class Toetsmoment;

class Dekking {
public:
    [[nodiscard]] bool isVolledig() const;
    void voegToe(const Dekking& andere);

private:
    std::shared_ptr<Leeruitkomst> leeruitkomst_;
    std::vector<std::shared_ptr<Beoordelingscriterium>> criteria_;
    std::vector<std::shared_ptr<Toetsmoment>> toetsmomenten_;
    std::vector<std::shared_ptr<Les>> lessen_;
};

} // namespace icde::domein

#endif // API_DOMEIN_DEKKING_HPP
