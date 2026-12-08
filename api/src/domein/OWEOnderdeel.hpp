#ifndef API_DOMEIN_OWEONDERDEEL_HPP
#define API_DOMEIN_OWEONDERDEEL_HPP

#include <string>

namespace icde::domein {

class OWE;

class OWEOnderdeel {
public:
    virtual ~OWEOnderdeel() = default;
    void deel();
    virtual void hergebruikIn(OWE& owe) = 0;

private:
    std::string id_;
    bool gedeeld_{};
};

} // namespace icde::domein

#endif // API_DOMEIN_OWEONDERDEEL_HPP
