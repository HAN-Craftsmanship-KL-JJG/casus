// Pattern: Domain Model, Information Expert for its own weeks (BR14).

#ifndef API_DOMAIN_ASSESSMENT_HPP
#define API_DOMAIN_ASSESSMENT_HPP

#include <memory>
#include <string>
#include <vector>

#include "AssessmentKind.hpp"
#include "Copyable.hpp"
#include "CourseUnitPart.hpp"
#include "Criterion.hpp"

namespace icde::domain {

class CourseUnit;
class Planning;

class Assessment : public CourseUnitPart, public Copyable {
public:
    // Throws when the start week is after the deadline week (BR14).
    // The assessment has both weeks, so it checks them (Information
    // Expert, design choice S1).
    Assessment(
        PartData data,
        std::string name,
        AssessmentKind kind,
        int startWeek,
        int deadlineWeek,
        std::vector<CriterionPtr> criteria
    );

    [[nodiscard]] CourseUnitPartPtr copyTo(Planning& planning) override;

    void reuseIn(CourseUnit& courseUnit) override;

    [[nodiscard]] std::string kind() const override;
    [[nodiscard]] std::string title() const override;

    [[nodiscard]] bool assesses(const Criterion& criterion) const;

    [[nodiscard]] bool includes(int week) const;

    // Link one criterion, or remove that link (K12).
    // Doing it twice gives the same result as doing it once.
    // Rubric finds the criterion, as for a lesson (BR14).
    void addCriterion(const CriterionPtr& criterion);
    void removeCriterion(const Criterion& criterion);

    // Change the name or the weeks, with the same rules as for a new
    // assessment (BR14).
    // Both weeks together, because the start week may not be after the
    // deadline week. Planning checks that they are within the duration.
    void changeName(const std::string& name);
    void changeWeeks(int startWeek, int deadlineWeek);

    [[nodiscard]] const std::string& name() const;
    [[nodiscard]] AssessmentKind assessmentKind() const;
    [[nodiscard]] int startWeek() const;
    [[nodiscard]] int deadlineWeek() const;
    [[nodiscard]] const std::vector<CriterionPtr>& criteria() const;

private:
    std::string name_;
    AssessmentKind kind_{};
    int startWeek_{};
    int deadlineWeek_{};
    std::vector<CriterionPtr> criteria_;
};

// A short name, so a declaration fits on one line.
using AssessmentPtr = std::shared_ptr<Assessment>;

} // namespace icde::domain

#endif // API_DOMAIN_ASSESSMENT_HPP
