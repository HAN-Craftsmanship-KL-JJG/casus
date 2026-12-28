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
    void reuseIn(CourseUnit& courseUnit) override;

    [[nodiscard]] CriterionPtr addCriterion(
        const std::string& code,
        const std::string& name,
        int weight,
        int minimumScore,
        const std::string& explanation,
        const std::map<int, std::string>& levels,
        const std::vector<LearningOutcomePtr>& learningOutcomes
    );

    void removeCriterion(const std::string& code);

private:
    std::string name_;
    std::vector<CriterionPtr> criteria_;
};

// A short name, so a declaration fits on one line.
using DimensionPtr = std::shared_ptr<Dimension>;

} // namespace icde::domain

#endif // API_DOMAIN_DIMENSION_HPP
