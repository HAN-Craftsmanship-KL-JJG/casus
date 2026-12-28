#ifndef API_APPLICATIE_CONTROLEERCONSISTENTIEHANDLER_HPP
#define API_APPLICATIE_CONTROLEERCONSISTENTIEHANDLER_HPP

#include <string>
#include <vector>

#include "Consistentieregel.hpp"
#include "OWERepository.hpp"
#include "Overtreding.hpp"

namespace icde::applicatie {

// Runs UC05. It knows only the interface Consistentieregel, not which rules there are.
// So a new rule changes main.cpp and not this class (Strategy, Open Closed Principle, K4).
class ControleerConsistentieHandler {
public:
    explicit ControleerConsistentieHandler(domein::OWERepository& owes,
                                           std::vector<const domein::Consistentieregel*> regels);
    [[nodiscard]] std::vector<domein::Overtreding> controleer(const std::string& oweCode) const;

private:
    domein::OWERepository* owes_;
    std::vector<const domein::Consistentieregel*> regels_;
};

} // namespace icde::applicatie

#endif // API_APPLICATIE_CONTROLEERCONSISTENTIEHANDLER_HPP
