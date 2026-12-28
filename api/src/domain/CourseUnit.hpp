#ifndef API_DOMAIN_COURSEUNIT_HPP
#define API_DOMAIN_COURSEUNIT_HPP

#include <memory>
#include <string>
#include <vector>

#include "CourseUnitPart.hpp"
#include "Coverage.hpp"
#include "LearningOutcome.hpp"
#include "OutcomeUnit.hpp"
#include "Planning.hpp"
#include "Rubric.hpp"

namespace icde::domain {

class CourseUnit {
public:
    [[nodiscard]] OutcomeUnitPtr addOutcomeUnit(
        const std::string& name,
        int credits
    );

    void removeOutcomeUnit(const std::string& name);

    [[nodiscard]] LearningOutcomePtr addLearningOutcome(
        const std::string& outcomeUnitName,
        int number,
        const std::string& description
    );

    void reuse(const LearningOutcomePtr& learningOutcome);

    void remove(const CourseUnitPart& part);

    [[nodiscard]] bool contains(const CourseUnitPart& part) const;

    [[nodiscard]] CourseUnitPartPtr findPart(const std::string& partId) const;

    [[nodiscard]] std::vector<LearningOutcomePtr> findLearningOutcomes(
        const std::vector<int>& numbers
    ) const;

    [[nodiscard]] std::vector<LearningOutcomePtr> getLearningOutcomes() const;
    [[nodiscard]] std::vector<Coverage> determineCoverage() const;

private:
    std::string code_;
    std::string name_;
    int credits_{};
    std::vector<OutcomeUnitPtr> outcomeUnits_;
    RubricPtr rubric_;
    PlanningPtr planning_;
    std::vector<LearningOutcomePtr> reused_;
};

// A short name, so a declaration fits on one line.
using CourseUnitPtr = std::shared_ptr<CourseUnit>;

} // namespace icde::domain

#endif // API_DOMAIN_COURSEUNIT_HPP
