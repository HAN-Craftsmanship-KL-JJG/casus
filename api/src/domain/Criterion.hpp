#ifndef API_DOMAIN_CRITERION_HPP
#define API_DOMAIN_CRITERION_HPP

#include <memory>
#include <string>
#include <vector>

namespace icde::domain {

class LearningOutcome;
class Level;

class Criterion {
public:
    [[nodiscard]] bool tests(const LearningOutcome& learningOutcome) const;

private:
    std::string code_;
    std::string name_;
    int weight_{};
    int minimumScore_{};
    std::string explanation_;
    std::vector<std::shared_ptr<Level>> levels_;
    std::vector<std::shared_ptr<LearningOutcome>> learningOutcomes_;
};

} // namespace icde::domain

#endif // API_DOMAIN_CRITERION_HPP
