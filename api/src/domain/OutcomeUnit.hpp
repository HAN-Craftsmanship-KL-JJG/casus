#ifndef API_DOMAIN_OUTCOMEUNIT_HPP
#define API_DOMAIN_OUTCOMEUNIT_HPP

#include <memory>
#include <string>
#include <vector>

#include "LearningOutcome.hpp"

namespace icde::domain {

class OutcomeUnit {
public:
    [[nodiscard]] LearningOutcomePtr addLearningOutcome(
        int number,
        const std::string& description
    );

private:
    std::string name_;
    int credits_{};
    std::vector<LearningOutcomePtr> learningOutcomes_;
};

// A short name, so a declaration fits on one line.
using OutcomeUnitPtr = std::shared_ptr<OutcomeUnit>;

} // namespace icde::domain

#endif // API_DOMAIN_OUTCOMEUNIT_HPP
