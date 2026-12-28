// Pattern: Domain Model, Information Expert for its own criteria (BR2).

#ifndef API_DOMAIN_LESSON_HPP
#define API_DOMAIN_LESSON_HPP

#include <memory>
#include <string>
#include <vector>

#include "Copyable.hpp"
#include "CourseUnitPart.hpp"
#include "Criterion.hpp"

namespace icde::domain {

class CourseUnit;
class Planning;

class Lesson : public CourseUnitPart, public Copyable {
public:
    Lesson(
        PartData data,
        std::string name,
        int week,
        std::string description,
        std::vector<CriterionPtr> criteria
    );

    [[nodiscard]] CourseUnitPartPtr copyTo(Planning& planning) override;

    void reuseIn(CourseUnit& courseUnit) override;

    [[nodiscard]] std::string kind() const override;
    [[nodiscard]] std::string title() const override;
    [[nodiscard]] bool hasCriteria() const;

    [[nodiscard]] bool covers(const Criterion& criterion) const;

    // Link one criterion, or remove that link (K12).
    // Doing it twice gives the same result as doing it once.
    // Rubric finds the criterion, because it knows all criteria (BR11).
    void addCriterion(const CriterionPtr& criterion);
    void removeCriterion(const Criterion& criterion);

    // Change one field, with the same rules as for a new lesson (BR11).
    // Planning changes the week, because it knows the duration.
    void changeName(const std::string& name);
    void changeWeek(int week);
    void changeDescription(const std::string& description);

    [[nodiscard]] const std::string& name() const;
    [[nodiscard]] int week() const;
    [[nodiscard]] const std::string& description() const;
    [[nodiscard]] const std::vector<CriterionPtr>& criteria() const;

private:
    std::string name_;
    int week_{};
    std::string description_;
    std::vector<CriterionPtr> criteria_;
};

// A short name, so a declaration fits on one line.
using LessonPtr = std::shared_ptr<Lesson>;

} // namespace icde::domain

#endif // API_DOMAIN_LESSON_HPP
