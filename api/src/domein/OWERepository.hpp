#ifndef API_DOMEIN_OWEREPOSITORY_HPP
#define API_DOMEIN_OWEREPOSITORY_HPP

#include <memory>
#include <string>
#include <vector>

namespace icde::domein {

class EVL;
class OWE;
class OWEOnderdeel;

// Finds and stores OWEs (Repository, design choice K2).
// The domein owns this interface and the datalaag implements it, so the domein does not depend on
// the database (Dependency Inversion Principle).
class OWERepository {
public:
    virtual ~OWERepository() = default;
    // Empty when no OWE has this code.
    [[nodiscard]] virtual std::shared_ptr<OWE> zoek(const std::string& code) const = 0;
    // All OWEs, sorted by code.
    [[nodiscard]] virtual std::vector<std::shared_ptr<OWE>> zoekAlle() const = 0;
    [[nodiscard]] virtual std::vector<std::shared_ptr<OWEOnderdeel>>
    zoekGedeeldeOnderdelen() const = 0;
    [[nodiscard]] virtual std::shared_ptr<OWEOnderdeel>
    zoekGedeeldOnderdeel(const std::string& onderdeelId) const = 0;
    [[nodiscard]] virtual bool wordtHergebruikt(const std::string& onderdeelId) const = 0;
    // Stores what is new in the OWE: the OWE itself, EVLs, lessen, toetsmomenten and reuse.
    // It never changes or deletes what is already stored.
    // Another user can have changed that in the meantime, and bewaar would undo it (K8).
    // UC02 and UC03 add the new leeruitkomsten and dimensies here.
    virtual void bewaar(const OWE& owe) = 0;
    // Changes one field, only when it still has the oudeWaarde (K8).
    // The veld names the class and the attribute, such as "OWE.naam".
    // Gives false when another user changed or deleted it first.
    [[nodiscard]] virtual bool wijzigVeld(const std::string& objectId, const std::string& veld,
                                          const std::string& oudeWaarde,
                                          const std::string& nieuweWaarde) = 0;
    virtual void verwijder(const OWE& owe) = 0;
    // Apart from bewaar, because bewaar cannot tell an EVL that this user deleted from an EVL that
    // another user added.
    virtual void verwijderEVL(const EVL& evl) = 0;
};

} // namespace icde::domein

#endif // API_DOMEIN_OWEREPOSITORY_HPP
