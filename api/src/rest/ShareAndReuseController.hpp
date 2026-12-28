#ifndef API_REST_SHAREANDREUSECONTROLLER_HPP
#define API_REST_SHAREANDREUSECONTROLLER_HPP

#include <json/value.h>

#include <string>

#include "DeelOnderdeelHandler.hpp"
#include "HergebruikOnderdeelHandler.hpp"

namespace icde::rest {

// Translates the REST calls of UC07 and UC09 to calls of their handlers (Remote Facade).
// One controller for two handlers: UC09 has one endpoint, and both are about shared onderdelen.
class ShareAndReuseController {
public:
    ShareAndReuseController(applicatie::DeelOnderdeelHandler& share,
                            applicatie::HergebruikOnderdeelHandler& reuse);

    void deel(const std::string& code, const std::string& onderdeelId);
    [[nodiscard]] Json::Value geefGedeeldeOnderdelen(const std::string& code) const;
    void opnemenOnderdeel(const std::string& code, const std::string& onderdeelId);
    void opnemenKopie(const std::string& code, const Json::Value& message);

private:
    applicatie::DeelOnderdeelHandler* share_;
    applicatie::HergebruikOnderdeelHandler* reuse_;
};

} // namespace icde::rest

#endif // API_REST_SHAREANDREUSECONTROLLER_HPP
