// Pattern: Domain Model, Creator of its outcome units (K7).
// Pattern: Identity Field for the id.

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

// The fields of a course unit itself, without its parts.
// A struct, for the same reason as CriterionData.
struct CourseUnitData {
    // Empty for a new course unit, see PartData.
    std::string id;
    std::string code;
    std::string name;
    // The name and not the Programme itself, because Programme already points
    // to its course units.
    // The repository needs only this key to store the course unit
    // (Foreign Key Mapping).
    std::string programmeName;
    int credits{};
};

class CourseUnit {
public:
    // Throws when the data breaks BR8.
    CourseUnit(
        CourseUnitData data,
        std::vector<OutcomeUnitPtr> outcomeUnits,
        RubricPtr rubric,
        PlanningPtr planning,
        std::vector<LearningOutcomePtr> reused = {}
    );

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

    // Change one field, with the same rules as for a new course unit (BR8).
    // There is no operation for the code: the API finds a
    // course unit by its code.
    void changeName(const std::string& name);
    void changeCredits(int credits);

    // Empty when the course unit has no outcome unit with this name.
    [[nodiscard]] OutcomeUnitPtr findOutcomeUnit(const std::string& name) const;

    // Own and reused parts apart, because a course unit may change only
    // its own parts (BR7).
    [[nodiscard]] std::vector<CourseUnitPartPtr> listOwnParts() const;
    [[nodiscard]] std::vector<CourseUnitPartPtr> listReusedParts() const;

    [[nodiscard]] const std::string& id() const;
    [[nodiscard]] const std::string& code() const;
    [[nodiscard]] const std::string& name() const;
    [[nodiscard]] const std::string& programmeName() const;
    [[nodiscard]] int credits() const;
    [[nodiscard]] const std::vector<OutcomeUnitPtr>& outcomeUnits() const;
    [[nodiscard]] Rubric& rubric();
    [[nodiscard]] const Rubric& rubric() const;
    [[nodiscard]] Planning& planning();
    [[nodiscard]] const Planning& planning() const;

private:
    std::string id_;
    std::string code_;
    std::string name_;
    std::string programmeName_;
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
