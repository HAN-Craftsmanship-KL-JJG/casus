#ifndef API_DOMAIN_PLANNING_HPP
#define API_DOMAIN_PLANNING_HPP

#include <memory>
#include <string>
#include <vector>

#include "AssessmentKind.hpp"

namespace icde::domain {

class Criterion;
class Lesson;
class CourseUnitPart;
class Assessment;

class Planning {
public:
    [[nodiscard]] std::shared_ptr<Lesson> addLesson(
        const std::string& name,
        int week,
        const std::string& description,
        const std::vector<std::shared_ptr<Criterion>>& criteria
    );

    [[nodiscard]] std::shared_ptr<Assessment> addAssessment(
        const std::string& name,
        AssessmentKind kind,
        int startWeek,
        int deadlineWeek,
        const std::vector<std::shared_ptr<Criterion>>& criteria
    );

    void reuse(const std::shared_ptr<Lesson>& lesson);

    void reuse(const std::shared_ptr<Assessment>& assessment);

    [[nodiscard]] bool remove(const CourseUnitPart& part);

    [[nodiscard]] bool contains(const CourseUnitPart& part) const;

    [[nodiscard]] std::shared_ptr<CourseUnitPart> findPart(
        const std::string& partId
    ) const;

    [[nodiscard]] std::vector<std::shared_ptr<Lesson>> getLessons() const;

    [[nodiscard]] std::vector<std::shared_ptr<Assessment>>
    getAssessments() const;

private:
    int numberOfWeeks_{};
    std::vector<std::shared_ptr<Lesson>> lessons_;
    std::vector<std::shared_ptr<Assessment>> assessments_;
    std::vector<std::shared_ptr<Lesson>> reusedLessons_;
    std::vector<std::shared_ptr<Assessment>> reusedAssessments_;

    void checkWeek(int week);
};

} // namespace icde::domain

#endif // API_DOMAIN_PLANNING_HPP
