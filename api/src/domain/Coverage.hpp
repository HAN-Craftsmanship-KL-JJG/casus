// Pattern: Domain Model, the result of UC08.

#ifndef API_DOMAIN_COVERAGE_HPP
#define API_DOMAIN_COVERAGE_HPP

#include <vector>

#include "Assessment.hpp"
#include "Criterion.hpp"
#include "LearningOutcome.hpp"
#include "Lesson.hpp"

namespace icde::domain {

// The criteria, assessments and lessons that contribute to one learning
// outcome.
// ICDE determines it again for each question and never stores it.
class Coverage {
public:
    Coverage(
        LearningOutcomePtr learningOutcome,
        std::vector<CriterionPtr> criteria,
        std::vector<AssessmentPtr> assessments,
        std::vector<LessonPtr> lessons
    );

    // False when one of the three lists is empty (BR1, BR3, BR4).
    [[nodiscard]] bool isComplete() const;

    // Adds what the coverage of the same learning outcome in another course
    // unit has more. A reused part is in both, and counts once.
    void merge(const Coverage& other);

    [[nodiscard]] const LearningOutcome& learningOutcome() const;
    [[nodiscard]] const std::vector<CriterionPtr>& criteria() const;
    [[nodiscard]] const std::vector<AssessmentPtr>& assessments() const;
    [[nodiscard]] const std::vector<LessonPtr>& lessons() const;

private:
    LearningOutcomePtr learningOutcome_;
    std::vector<CriterionPtr> criteria_;
    std::vector<AssessmentPtr> assessments_;
    std::vector<LessonPtr> lessons_;
};

} // namespace icde::domain

#endif // API_DOMAIN_COVERAGE_HPP
