#ifndef API_APPLICATIE_DEELONDERDEELHANDLER_HPP
#define API_APPLICATIE_DEELONDERDEELHANDLER_HPP

#include <string>

#include "OWERepository.hpp"

namespace icde::applicatie {

// Runs UC09. A handler of its own, because another actor uses it than the other handlers
// (Single Responsibility Principle, K1).
class DeelOnderdeelHandler {
public:
    explicit DeelOnderdeelHandler(domein::OWERepository& owes);
    void deel(const std::string& oweCode, const std::string& onderdeelId);

private:
    domein::OWERepository* owes_;
};

} // namespace icde::applicatie

#endif // API_APPLICATIE_DEELONDERDEELHANDLER_HPP
