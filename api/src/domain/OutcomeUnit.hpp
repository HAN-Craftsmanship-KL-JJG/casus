#ifndef API_DOMAIN_OUTCOMEUNIT_HPP
#define API_DOMAIN_OUTCOMEUNIT_HPP

#include <memory>
#include <string>
#include <vector>

namespace icde::domain {

class LearningOutcome;

class OutcomeUnit {
public:
    [[nodiscard]] std::shared_ptr<LearningOutcome> addLearningOutcome(
        int number,
        const std::string& description
    );

private:
    std::string name_;
    int credits_{};
    std::vector<std::shared_ptr<LearningOutcome>> learningOutcomes_;
};

} // namespace icde::domain

#endif // API_DOMAIN_OUTCOMEUNIT_HPP
