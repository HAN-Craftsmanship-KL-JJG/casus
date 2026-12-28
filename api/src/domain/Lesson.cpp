// Pattern: Domain Model, Information Expert for its own criteria (BR2).

#include "Lesson.hpp"

#include <algorithm>
#include <memory>
#include <string>
#include <utility>
#include <vector>

#include "CourseUnit.hpp"
#include "CourseUnitPart.hpp"
#include "Criterion.hpp"
#include "Planning.hpp"
#include "Rubric.hpp"
#include "validation.hpp"

namespace icde::domain {

Lesson::Lesson(
    PartData data,
    std::string name,
    int week,
    std::string description,
    std::vector<CriterionPtr> criteria
)
    : CourseUnitPart(std::move(data)), name_(std::move(name)), week_(week),
      description_(std::move(description)), criteria_(std::move(criteria)) {}

CourseUnitPartPtr Lesson::copyTo(Planning& planning) {
    // Through addLesson, so Planning checks the week as for any new
    // lesson (design choice S3).
    // Without criteria, because those belong to the other course unit (BR11).
    return planning.addLesson(name_, week_, description_, {});
}

void Lesson::reuseIn(CourseUnit& courseUnit) {
    // The lesson knows its criteria, and the rubric knows if the course unit
    // has them. Planning checks the week (K10).
    courseUnit.rubric().requireCriteria(criteria_);
    courseUnit.planning().reuse(
        std::static_pointer_cast<Lesson>(shared_from_this())
    );
}

std::string Lesson::kind() const {
    return "LESSON";
}

std::string Lesson::title() const {
    return name_;
}

bool Lesson::hasCriteria() const {
    return !criteria_.empty();
}

bool Lesson::covers(const Criterion& criterion) const {
    return std::ranges::any_of(criteria_, [&criterion](const auto& item) {
        return item.get() == &criterion;
    });
}

void Lesson::addCriterion(const CriterionPtr& criterion) {
    if (!covers(*criterion)) {
        criteria_.push_back(criterion);
    }
}

void Lesson::removeCriterion(const Criterion& criterion) {
    std::erase_if(criteria_, [&criterion](const auto& item) {
        return item->isSameAs(criterion);
    });
}

void Lesson::changeName(const std::string& name) {
    requireNotEmpty("The name of the lesson", name);
    name_ = name;
}

void Lesson::changeWeek(int week) {
    week_ = week;
}

void Lesson::changeDescription(const std::string& description) {
    description_ = description;
}

const std::string& Lesson::name() const {
    return name_;
}

int Lesson::week() const {
    return week_;
}

const std::string& Lesson::description() const {
    return description_;
}

const std::vector<CriterionPtr>& Lesson::criteria() const {
    return criteria_;
}

} // namespace icde::domain
