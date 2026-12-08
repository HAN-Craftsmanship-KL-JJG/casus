#ifndef API_APPLICATIE_DEELONDERDEELHANDLER_HPP
#define API_APPLICATIE_DEELONDERDEELHANDLER_HPP

#include <string>

#include "OWERepository.hpp"

namespace icde::applicatie {

class DeelOnderdeelHandler {
public:
    explicit DeelOnderdeelHandler(domein::OWERepository& owes);
    void deel(const std::string& oweCode, const std::string& onderdeelId);

private:
    domein::OWERepository* owes_;
};

} // namespace icde::applicatie

#endif // API_APPLICATIE_DEELONDERDEELHANDLER_HPP
