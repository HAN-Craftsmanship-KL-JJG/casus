#ifndef API_DOMAIN_CRITERION_HPP
#define API_DOMAIN_CRITERION_HPP

#include <memory>
#include <string>
#include <vector>

#include "LearningOutcome.hpp"
#include "Level.hpp"

namespace icde::domain {

class Criterion {
public:
    [[nodiscard]] bool tests(const LearningOutcome& learningOutcome) const;

private:
    std::string code_;
    std::string name_;
    int weight_{};
    int minimumScore_{};
    std::string explanation_;
    std::vector<LevelPtr> levels_;
    std::vector<LearningOutcomePtr> learningOutcomes_;
};

// A short name, so a declaration fits on one line.
using CriterionPtr = std::shared_ptr<Criterion>;

} // namespace icde::domain

#endif // API_DOMAIN_CRITERION_HPP
