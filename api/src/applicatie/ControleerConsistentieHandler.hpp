#pragma once

#include <memory>
#include <string>
#include <vector>

#include "Consistentieregel.hpp"
#include "OWERepository.hpp"
#include "Overtreding.hpp"

namespace icde::applicatie {

class ControleerConsistentieHandler {
public:
    explicit ControleerConsistentieHandler(
        domein::OWERepository& owes,
        std::vector<std::shared_ptr<const domein::Consistentieregel>> regels);
    [[nodiscard]] std::vector<domein::Overtreding> controleer(const std::string& oweCode) const;

private:
    domein::OWERepository* owes_;
    std::vector<std::shared_ptr<const domein::Consistentieregel>> regels_;
};

} // namespace icde::applicatie
