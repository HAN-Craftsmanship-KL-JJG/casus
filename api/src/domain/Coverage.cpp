// Pattern: Domain Model, the result of UC08.

#include "Coverage.hpp"

#include <algorithm>
#include <memory>
#include <utility>
#include <vector>

#include "Assessment.hpp"
#include "Criterion.hpp"
#include "LearningOutcome.hpp"
#include "Lesson.hpp"

namespace icde::domain {

namespace {

// Compares the id, not the address (Identity Field).
// A template, because criteria, assessments and lessons all have an id, but
// a criterion is no CourseUnitPart.
template <typename T>
void addMissing(
    std::vector<std::shared_ptr<T>>& items,
    const std::vector<std::shared_ptr<T>>& others
) {
    for (const auto& other : others) {
        if (std::ranges::none_of(items, [&other](const auto& item) {
                return item->id() == other->id();
            })) {
            items.push_back(other);
        }
    }
}

} // namespace

Coverage::Coverage(
    LearningOutcomePtr learningOutcome,
    std::vector<CriterionPtr> criteria,
    std::vector<AssessmentPtr> assessments,
    std::vector<LessonPtr> lessons
)
    : learningOutcome_(std::move(learningOutcome)),
      criteria_(std::move(criteria)), assessments_(std::move(assessments)),
      lessons_(std::move(lessons)) {}

bool Coverage::isComplete() const {
    return !criteria_.empty() && !assessments_.empty() && !lessons_.empty();
}

void Coverage::merge(const Coverage& other) {
    addMissing(criteria_, other.criteria_);
    addMissing(assessments_, other.assessments_);
    addMissing(lessons_, other.lessons_);
}

const LearningOutcome& Coverage::learningOutcome() const {
    return *learningOutcome_;
}

const std::vector<CriterionPtr>& Coverage::criteria() const {
    return criteria_;
}

const std::vector<AssessmentPtr>& Coverage::assessments() const {
    return assessments_;
}

const std::vector<LessonPtr>& Coverage::lessons() const {
    return lessons_;
}

} // namespace icde::domain
