#ifndef API_DOMAIN_PLANNING_HPP
#define API_DOMAIN_PLANNING_HPP

#include <memory>
#include <string>
#include <vector>

#include "Assessment.hpp"
#include "AssessmentKind.hpp"
#include "CourseUnitPart.hpp"
#include "Criterion.hpp"
#include "Lesson.hpp"

namespace icde::domain {

class Planning {
public:
    [[nodiscard]] LessonPtr addLesson(
        const std::string& name,
        int week,
        const std::string& description,
        const std::vector<CriterionPtr>& criteria
    );

    [[nodiscard]] AssessmentPtr addAssessment(
        const std::string& name,
        AssessmentKind kind,
        int startWeek,
        int deadlineWeek,
        const std::vector<CriterionPtr>& criteria
    );

    void reuse(const LessonPtr& lesson);

    void reuse(const AssessmentPtr& assessment);

    [[nodiscard]] bool remove(const CourseUnitPart& part);

    [[nodiscard]] bool contains(const CourseUnitPart& part) const;

    [[nodiscard]] CourseUnitPartPtr findPart(const std::string& partId) const;

    [[nodiscard]] std::vector<LessonPtr> getLessons() const;
    [[nodiscard]] std::vector<AssessmentPtr> getAssessments() const;

private:
    int numberOfWeeks_{};
    std::vector<LessonPtr> lessons_;
    std::vector<AssessmentPtr> assessments_;
    std::vector<LessonPtr> reusedLessons_;
    std::vector<AssessmentPtr> reusedAssessments_;

    void checkWeek(int week);
};

// A short name, so a declaration fits on one line.
using PlanningPtr = std::shared_ptr<Planning>;

} // namespace icde::domain

#endif // API_DOMAIN_PLANNING_HPP
