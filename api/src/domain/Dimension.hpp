#ifndef API_DOMAIN_DIMENSION_HPP
#define API_DOMAIN_DIMENSION_HPP

#include <map>
#include <memory>
#include <string>
#include <vector>

#include "CourseUnitPart.hpp"

namespace icde::domain {

class Criterion;
class LearningOutcome;
class CourseUnit;

class Dimension : public CourseUnitPart {
public:
    void reuseIn(CourseUnit& courseUnit) override;

    [[nodiscard]] std::shared_ptr<Criterion> addCriterion(
        const std::string& code,
        const std::string& name,
        int weight,
        int minimumScore,
        const std::string& explanation,
        const std::map<int, std::string>& levels,
        const std::vector<std::shared_ptr<LearningOutcome>>& learningOutcomes
    );

    void removeCriterion(const std::string& code);

private:
    std::string name_;
    std::vector<std::shared_ptr<Criterion>> criteria_;
};

} // namespace icde::domain

#endif // API_DOMAIN_DIMENSION_HPP
