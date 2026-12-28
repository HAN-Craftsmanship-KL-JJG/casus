// Pattern: Domain Model, a kind of CourseUnitPart.

#ifndef API_DOMAIN_LEARNINGOUTCOME_HPP
#define API_DOMAIN_LEARNINGOUTCOME_HPP

#include <memory>
#include <string>

#include "CourseUnitPart.hpp"

namespace icde::domain {

class CourseUnit;

class LearningOutcome : public CourseUnitPart {
public:
    // Throws when the data breaks BR9.
    LearningOutcome(PartData data, int number, const std::string& description);

    // Only checks the number itself. CourseUnit.changeLearningOutcomeNumber
    // also checks that the number is unique.
    void changeNumber(int number);
    void changeDescription(const std::string& description);

    void reuseIn(CourseUnit& courseUnit) override;

    [[nodiscard]] std::string kind() const override;
    [[nodiscard]] std::string title() const override;

    [[nodiscard]] int number() const;
    [[nodiscard]] const std::string& description() const;

private:
    int number_{};
    std::string description_;
};

// A short name, so a declaration fits on one line.
using LearningOutcomePtr = std::shared_ptr<LearningOutcome>;

} // namespace icde::domain

#endif // API_DOMAIN_LEARNINGOUTCOME_HPP
