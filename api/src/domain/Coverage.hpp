// Pattern: Domain Model, the result of UC08.

#ifndef API_DOMAIN_COVERAGE_HPP
#define API_DOMAIN_COVERAGE_HPP

#include <vector>

#include "Assessment.hpp"
#include "Criterion.hpp"
#include "LearningOutcome.hpp"
#include "Lesson.hpp"

namespace icde::domain {

class Coverage {
public:
    [[nodiscard]] bool isComplete() const;

    void merge(const Coverage& other);

private:
    LearningOutcomePtr learningOutcome_;
    std::vector<CriterionPtr> criteria_;
    std::vector<AssessmentPtr> assessments_;
    std::vector<LessonPtr> lessons_;
};

} // namespace icde::domain

#endif // API_DOMAIN_COVERAGE_HPP
