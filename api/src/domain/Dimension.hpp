// Pattern: Domain Model, a kind of CourseUnitPart.

#ifndef API_DOMAIN_DIMENSION_HPP
#define API_DOMAIN_DIMENSION_HPP

#include <map>
#include <memory>
#include <string>
#include <vector>

#include "CourseUnitPart.hpp"
#include "Criterion.hpp"
#include "LearningOutcome.hpp"

namespace icde::domain {

class CourseUnit;

class Dimension : public CourseUnitPart {
public:
    Dimension(
        PartData data,
        std::string name,
        std::vector<CriterionPtr> criteria
    );

    void reuseIn(CourseUnit& courseUnit) override;

    [[nodiscard]] std::string kind() const override;
    [[nodiscard]] std::string title() const override;

    // Throws when a value is not valid, or when the criterion has no level or
    // learning outcome. Rubric checks that the code is free.
    [[nodiscard]] CriterionPtr addCriterion(
        const std::string& code,
        const std::string& name,
        int weight,
        int minimumScore,
        const std::string& explanation,
        const std::map<int, std::string>& levels,
        const std::vector<LearningOutcomePtr>& learningOutcomes
    );

    // Throws when it is the last criterion.
    void removeCriterion(const std::string& code);

    // Empty when the dimension has no criterion with this code.
    [[nodiscard]] CriterionPtr findCriterion(const std::string& code) const;

    [[nodiscard]] const std::string& name() const;
    [[nodiscard]] const std::vector<CriterionPtr>& criteria() const;

private:
    std::string name_;
    std::vector<CriterionPtr> criteria_;
};

// A short name, so a declaration fits on one line.
using DimensionPtr = std::shared_ptr<Dimension>;

} // namespace icde::domain

#endif // API_DOMAIN_DIMENSION_HPP
