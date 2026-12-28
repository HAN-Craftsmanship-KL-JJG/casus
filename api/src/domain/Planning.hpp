// Pattern: Domain Model, Creator of lessons and assessments (K7).
// Pattern: Pure Fabrication that takes them out of CourseUnit (K9).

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

// The lists of a planning, for the repository that loads them.
// A struct, because two lists of the same type are easy to swap as parameters.
struct PlanningData {
    std::vector<LessonPtr> lessons;
    std::vector<AssessmentPtr> assessments;
    std::vector<LessonPtr> reusedLessons;
    std::vector<AssessmentPtr> reusedAssessments;
};

class Planning {
public:
    explicit Planning(int numberOfWeeks, PlanningData data = {});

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

    // Throws when the week is outside the duration (BR11).
    void changeLessonWeek(Lesson& lesson, int week) const;

    // Throws when a week is outside the duration, or when the start week is
    // after the deadline week (BR14).
    void changeAssessmentWeeks(
        Assessment& assessment,
        int startWeek,
        int deadlineWeek
    ) const;

    void reuse(const LessonPtr& lesson);

    void reuse(const AssessmentPtr& assessment);

    [[nodiscard]] bool remove(const CourseUnitPart& part);

    [[nodiscard]] bool contains(const CourseUnitPart& part) const;

    [[nodiscard]] CourseUnitPartPtr findPart(const std::string& partId) const;

    // Empty when no own lesson or assessment has this id.
    // Without the reused ones, because only the course unit of origin
    // may change those (BR7).
    [[nodiscard]] LessonPtr findOwnLesson(const std::string& partId) const;
    [[nodiscard]] AssessmentPtr findOwnAssessment(
        const std::string& partId
    ) const;

    [[nodiscard]] std::vector<LessonPtr> getLessons() const;
    [[nodiscard]] std::vector<AssessmentPtr> getAssessments() const;

    // Refuses a shorter duration when an own lesson or assessment falls
    // outside it (BR11, BR14).
    void changeNumberOfWeeks(int numberOfWeeks);

    [[nodiscard]] int numberOfWeeks() const;

    // Own and reused apart, because only the course unit of origin may
    // change a part (BR7).
    [[nodiscard]] const std::vector<LessonPtr>& ownLessons() const;
    [[nodiscard]] const std::vector<AssessmentPtr>& ownAssessments() const;
    [[nodiscard]] const std::vector<LessonPtr>& reusedLessons() const;
    [[nodiscard]] const std::vector<AssessmentPtr>& reusedAssessments() const;

private:
    int numberOfWeeks_{};
    std::vector<LessonPtr> lessons_;
    std::vector<AssessmentPtr> assessments_;
    std::vector<LessonPtr> reusedLessons_;
    std::vector<AssessmentPtr> reusedAssessments_;

    void checkWeek(int week) const;
};

// A short name, so a declaration fits on one line.
using PlanningPtr = std::shared_ptr<Planning>;

} // namespace icde::domain

#endif // API_DOMAIN_PLANNING_HPP
