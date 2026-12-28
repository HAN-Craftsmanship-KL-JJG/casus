#ifndef API_DOMEIN_OWEONDERDEEL_HPP
#define API_DOMEIN_OWEONDERDEEL_HPP

#include <memory>
#include <string>

namespace icde::domein {

class OWE;

// What every onderdeel has in the database.
// A new onderdeel has an empty id: the database makes the id when it stores the onderdeel.
struct OnderdeelData {
    std::string id;
    bool gedeeld{};
};

// The part of an OWE that other OWEs can reuse.
// An abstract base class, because sharing and reuse work the same for all four kinds (D2).
// enable_shared_from_this lets hergebruikIn give the OWE this same object, not a copy (BR6).
class OWEOnderdeel : public std::enable_shared_from_this<OWEOnderdeel> {
public:
    explicit OWEOnderdeel(OnderdeelData data);
    virtual ~OWEOnderdeel() = default;

    void deel();
    // Each kind chooses the list of the OWE it belongs in.
    // So no other class tests the kind (Polymorphism, design choice K6).
    virtual void hergebruikIn(OWE& owe) = 0;

    // For the user interface: the kind, such as LESSON, and a text to recognise the onderdeel by.
    [[nodiscard]] virtual std::string kind() const = 0;
    [[nodiscard]] virtual std::string title() const = 0;

    [[nodiscard]] const std::string& id() const;
    [[nodiscard]] bool isShared() const;

    // Compares the id, not the address (Identity Field).
    // The repository can load the same onderdeel twice, once for each OWE that uses it.
    [[nodiscard]] bool isSameAs(const OWEOnderdeel& andere) const;

private:
    std::string id_;
    bool gedeeld_{};
};

} // namespace icde::domein

#endif // API_DOMEIN_OWEONDERDEEL_HPP
