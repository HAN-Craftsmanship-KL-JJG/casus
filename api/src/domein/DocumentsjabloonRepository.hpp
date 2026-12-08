#ifndef API_DOMEIN_DOCUMENTSJABLOONREPOSITORY_HPP
#define API_DOMEIN_DOCUMENTSJABLOONREPOSITORY_HPP

#include <memory>
#include <string>
#include <vector>

namespace icde::domein {

class Documentsjabloon;

class DocumentsjabloonRepository {
public:
    virtual ~DocumentsjabloonRepository() = default;
    [[nodiscard]] virtual std::shared_ptr<Documentsjabloon> zoek(const std::string& naam) const = 0;
    [[nodiscard]] virtual std::vector<std::shared_ptr<Documentsjabloon>> zoekAlle() const = 0;
    virtual void bewaar(const Documentsjabloon& sjabloon) = 0;
};

} // namespace icde::domein

#endif // API_DOMEIN_DOCUMENTSJABLOONREPOSITORY_HPP
