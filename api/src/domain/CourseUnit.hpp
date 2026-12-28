#ifndef API_DOMAIN_COURSEUNIT_HPP
#define API_DOMAIN_COURSEUNIT_HPP

#include <memory>
#include <string>
#include <vector>

#include "Coverage.hpp"

namespace icde::domain {

class OutcomeUnit;
class LearningOutcome;
class CourseUnitPart;
class Planning;
class Rubric;

class CourseUnit {
public:
    [[nodiscard]] std::shared_ptr<OutcomeUnit> addOutcomeUnit(
        const std::string& name,
        int credits
    );

    void removeOutcomeUnit(const std::string& name);

    [[nodiscard]] std::shared_ptr<LearningOutcome> addLearningOutcome(
        const std::string& outcomeUnitName,
        int number,
        const std::string& description
    );

    void reuse(const std::shared_ptr<LearningOutcome>& learningOutcome);

    void remove(const CourseUnitPart& part);

    [[nodiscard]] bool contains(const CourseUnitPart& part) const;

    [[nodiscard]] std::shared_ptr<CourseUnitPart> findPart(
        const std::string& partId
    ) const;

    [[nodiscard]] std::vector<std::shared_ptr<LearningOutcome>>
    findLearningOutcomes(const std::vector<int>& numbers) const;

    [[nodiscard]] std::vector<std::shared_ptr<LearningOutcome>>
    getLearningOutcomes() const;

    [[nodiscard]] std::vector<Coverage> determineCoverage() const;

private:
    std::string code_;
    std::string name_;
    int credits_{};
    std::vector<std::shared_ptr<OutcomeUnit>> outcomeUnits_;
    std::shared_ptr<Rubric> rubric_;
    std::shared_ptr<Planning> planning_;
    std::vector<std::shared_ptr<LearningOutcome>> reused_;
};

} // namespace icde::domain

#endif // API_DOMAIN_COURSEUNIT_HPP
