// Pattern: Domain Model, Creator of its outcome units, rubric and planning
// (K7).
// Pattern: Identity Field for the id.

#ifndef API_DOMAIN_COURSEUNIT_HPP
#define API_DOMAIN_COURSEUNIT_HPP

#include <memory>
#include <string>
#include <vector>

#include "CourseUnitPart.hpp"
#include "Coverage.hpp"
#include "Dimension.hpp"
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
    // The course unit gives this to its planning, which checks it.
    int numberOfWeeks{};
};

// The parts that a course unit already has in the database.
// Empty for a new course unit.
struct CourseUnitParts {
    std::vector<DimensionPtr> dimensions;
    std::vector<DimensionPtr> reusedDimensions;
    PlanningData planning;
    std::vector<LearningOutcomePtr> reusedLearningOutcomes;
};

class CourseUnit {
public:
    // Throws when the data breaks BR8.
    // The course unit makes its own rubric and planning, so it always
    // has exactly one of each (Creator, design choices K7 and K9).
    CourseUnit(
        CourseUnitData data,
        std::vector<OutcomeUnitPtr> outcomeUnits,
        CourseUnitParts parts = {}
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

    // Throws when another learning outcome of the course unit has the
    // number (BR9).
    void changeLearningOutcomeNumber(
        LearningOutcome& learningOutcome,
        int number
    ) const;

    void reuse(const LearningOutcomePtr& learningOutcome);

    // Removes an own part, or the reference to a reused part.
    // Throws when a criterion would test no learning outcome any more, or
    // when a reused lesson or assessment uses a criterion of the part (K11).
    void remove(const CourseUnitPart& part);

    [[nodiscard]] bool contains(const CourseUnitPart& part) const;

    [[nodiscard]] CourseUnitPartPtr findPart(const std::string& partId) const;

    // Own and reused. Throws when one of the numbers does not exist.
    [[nodiscard]] std::vector<LearningOutcomePtr> findLearningOutcomes(
        const std::vector<int>& numbers
    ) const;

    [[nodiscard]] std::vector<LearningOutcomePtr> getLearningOutcomes() const;

    // One coverage per learning outcome, own and reused.
    [[nodiscard]] std::vector<Coverage> determineCoverage() const;

    // Change one field, with the same rules as for a new course unit (BR8).
    // There is no operation for the code: the API finds a
    // course unit by its code.
    void changeName(const std::string& name);
    void changeCredits(int credits);

    // Empty when the course unit has no outcome unit with this name.
    [[nodiscard]] OutcomeUnitPtr findOutcomeUnit(const std::string& name) const;

    // Empty when none of its own learning outcomes has this id.
    // Without the reused ones, because only the course unit of origin
    // may change those (BR7).
    [[nodiscard]] LearningOutcomePtr findOwnLearningOutcome(
        const std::string& partId
    ) const;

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
    void requireFreeNumber(int number) const;
    void requireNoCriterionNeeds(const CourseUnitPart& part) const;
    void requireNoReusedPartNeeds(const CourseUnitPart& part) const;
    [[nodiscard]] bool removeLearningOutcome(const CourseUnitPart& part);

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
