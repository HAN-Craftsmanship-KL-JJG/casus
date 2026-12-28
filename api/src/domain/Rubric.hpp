// Pattern: Domain Model, Pure Fabrication that takes the dimensions out of
// CourseUnit (K9).

#ifndef API_DOMAIN_RUBRIC_HPP
#define API_DOMAIN_RUBRIC_HPP

#include <map>
#include <memory>
#include <string>
#include <vector>

#include "CourseUnitPart.hpp"
#include "Criterion.hpp"
#include "Dimension.hpp"
#include "LearningOutcome.hpp"

namespace icde::domain {

class Rubric {
public:
    Rubric() = default;

    Rubric(
        std::vector<DimensionPtr> dimensions,
        std::vector<DimensionPtr> reused
    );

    [[nodiscard]] DimensionPtr addDimension(
        const std::string& name,
        const std::string& criterionCode,
        const std::string& criterionName,
        int weight,
        int minimumScore,
        const std::string& explanation,
        const std::map<int, std::string>& levels,
        const std::vector<LearningOutcomePtr>& learningOutcomes
    );

    // Throws when an own or reused criterion has this code. Lessons and
    // assessments find a criterion by its code, so each code is there
    // only once.
    void requireFreeCriterionCode(const std::string& code) const;

    // Throws when a criterion of the dimension has a code that is in use (K10).
    void reuse(const DimensionPtr& dimension);

    [[nodiscard]] bool remove(const CourseUnitPart& part);

    [[nodiscard]] bool contains(const CourseUnitPart& part) const;

    [[nodiscard]] CourseUnitPartPtr findPart(const std::string& partId) const;

    // Empty when no own dimension has this name.
    // Without the reused ones, because only the course unit of origin
    // may change those (BR7).
    [[nodiscard]] DimensionPtr findDimension(const std::string& name) const;

    // Own and reused. Throws when one of the codes does not exist (BR11, BR14).
    [[nodiscard]] std::vector<CriterionPtr> findCriteria(
        const std::vector<std::string>& codes
    ) const;

    // Throws when the course unit does not have one of these criteria, own or
    // reused (BR11, BR14).
    // The rubric knows all criteria, so it checks this for a reused lesson or
    // assessment (Information Expert, K10).
    void requireCriteria(const std::vector<CriterionPtr>& criteria) const;

    [[nodiscard]] std::vector<CriterionPtr> getCriteria() const;

    // The criteria of one dimension, own or reused. Empty for another part.
    [[nodiscard]] std::vector<CriterionPtr> getCriteriaOf(
        const CourseUnitPart& part
    ) const;

    // Own and reused dimensions together, so the caller does not see
    // the difference (K3).
    [[nodiscard]] std::vector<DimensionPtr> listDimensions() const;

    // Apart, because only the course unit of origin may
    // change a dimension (BR7).
    [[nodiscard]] const std::vector<DimensionPtr>& ownDimensions() const;
    [[nodiscard]] const std::vector<DimensionPtr>& reusedDimensions() const;

private:
    std::vector<DimensionPtr> dimensions_;
    std::vector<DimensionPtr> reused_;
};

// A short name, so a declaration fits on one line.
using RubricPtr = std::shared_ptr<Rubric>;

} // namespace icde::domain

#endif // API_DOMAIN_RUBRIC_HPP
