#ifndef API_DOMEIN_OWEREPOSITORY_HPP
#define API_DOMEIN_OWEREPOSITORY_HPP

#include <memory>
#include <string>
#include <vector>

namespace icde::domein {

class OWE;
class OWEOnderdeel;

class OWERepository {
public:
    virtual ~OWERepository() = default;
    [[nodiscard]] virtual std::shared_ptr<OWE> zoek(const std::string& code) const = 0;
    [[nodiscard]] virtual std::vector<std::shared_ptr<OWEOnderdeel>>
    zoekGedeeldeOnderdelen() const = 0;
    [[nodiscard]] virtual std::shared_ptr<OWEOnderdeel>
    zoekGedeeldOnderdeel(const std::string& onderdeelId) const = 0;
    [[nodiscard]] virtual bool wordtHergebruikt(const std::string& onderdeelId) const = 0;
    virtual void bewaar(const OWE& owe) = 0;
    [[nodiscard]] virtual bool wijzigVeld(const std::string& objectId,
                                          const std::string& veld,
                                          const std::string& oudeWaarde,
                                          const std::string& nieuweWaarde) = 0;
    virtual void verwijder(const OWE& owe) = 0;
};

} // namespace icde::domein

#endif // API_DOMEIN_OWEREPOSITORY_HPP
