#include "ShareAndReuseController.hpp"

#include <json/value.h>

#include <memory>
#include <string>

#include "DeelOnderdeelHandler.hpp"
#include "HergebruikOnderdeelHandler.hpp"
#include "OWEOnderdeel.hpp"
#include "answer.hpp"
#include "courseUnitJson.hpp"

namespace icde::rest {

ShareAndReuseController::ShareAndReuseController(applicatie::DeelOnderdeelHandler& share,
                                                 applicatie::HergebruikOnderdeelHandler& reuse)
    : share_(&share), reuse_(&reuse) {}

void ShareAndReuseController::deel(const std::string& code, const std::string& onderdeelId) {
    share_->deel(code, onderdeelId);
}

Json::Value ShareAndReuseController::geefGedeeldeOnderdelen(const std::string& code) const {
    Json::Value onderdelen{Json::arrayValue};
    for (const std::shared_ptr<domein::OWEOnderdeel>& onderdeel :
         reuse_->geefGedeeldeOnderdelen(code)) {
        onderdelen.append(makeSharedPart(*onderdeel));
    }
    return onderdelen;
}

void ShareAndReuseController::opnemenOnderdeel(const std::string& code,
                                               const std::string& onderdeelId) {
    reuse_->opnemenOnderdeel(code, onderdeelId);
}

void ShareAndReuseController::opnemenKopie(const std::string& code, const Json::Value& message) {
    reuse_->opnemenKopie(code, readText(message, "partId"));
}

} // namespace icde::rest
