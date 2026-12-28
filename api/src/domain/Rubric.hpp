#ifndef API_DOMAIN_RUBRIC_HPP
#define API_DOMAIN_RUBRIC_HPP

#include <map>
#include <memory>
#include <string>
#include <vector>

namespace icde::domain {

class Criterion;
class Dimension;
class LearningOutcome;
class CourseUnitPart;

class Rubric {
public:
    [[nodiscard]] std::shared_ptr<Dimension> addDimension(
        const std::string& name,
        const std::string& criterionCode,
        const std::string& criterionName,
        int weight,
        int minimumScore,
        const std::string& explanation,
        const std::map<int, std::string>& levels,
        const std::vector<std::shared_ptr<LearningOutcome>>& learningOutcomes
    );

    void reuse(const std::shared_ptr<Dimension>& dimension);

    [[nodiscard]] bool remove(const CourseUnitPart& part);

    [[nodiscard]] bool contains(const CourseUnitPart& part) const;

    [[nodiscard]] std::shared_ptr<CourseUnitPart> findPart(
        const std::string& partId
    ) const;

    [[nodiscard]] std::shared_ptr<Dimension> findDimension(
        const std::string& name
    ) const;

    [[nodiscard]] std::vector<std::shared_ptr<Criterion>> findCriteria(
        const std::vector<std::string>& codes
    ) const;

    [[nodiscard]] std::vector<std::shared_ptr<Criterion>> getCriteria() const;

private:
    std::vector<std::shared_ptr<Dimension>> dimensions_;
    std::vector<std::shared_ptr<Dimension>> reused_;
};

} // namespace icde::domain

#endif // API_DOMAIN_RUBRIC_HPP
