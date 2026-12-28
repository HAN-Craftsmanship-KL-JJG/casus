// Pattern: Domain Model, Information Expert for its own weeks (BR14).

#include "Assessment.hpp"

#include <algorithm>
#include <memory>
#include <string>
#include <utility>
#include <vector>

#include "AssessmentKind.hpp"
#include "CourseUnit.hpp"
#include "CourseUnitPart.hpp"
#include "Criterion.hpp"
#include "InvalidInputException.hpp"
#include "Planning.hpp"
#include "Rubric.hpp"
#include "validation.hpp"

namespace icde::domain {

Assessment::Assessment(
    PartData data,
    std::string name,
    AssessmentKind kind,
    int startWeek,
    int deadlineWeek,
    std::vector<CriterionPtr> criteria
)
    : CourseUnitPart(std::move(data)), name_(std::move(name)), kind_(kind),
      criteria_(std::move(criteria)) {
    changeWeeks(startWeek, deadlineWeek);
}

CourseUnitPartPtr Assessment::copyTo(Planning& planning) {
    // The same choice as Lesson::copyTo, for BR14.
    return planning.addAssessment(name_, kind_, startWeek_, deadlineWeek_, {});
}

void Assessment::reuseIn(CourseUnit& courseUnit) {
    // The same checks as Lesson::reuseIn, for BR14.
    courseUnit.rubric().requireCriteria(criteria_);
    courseUnit.planning().reuse(
        std::static_pointer_cast<Assessment>(shared_from_this())
    );
}

std::string Assessment::kind() const {
    return "ASSESSMENT";
}

std::string Assessment::title() const {
    return name_;
}

bool Assessment::assesses(const Criterion& criterion) const {
    return std::ranges::any_of(criteria_, [&criterion](const auto& item) {
        return item.get() == &criterion;
    });
}

bool Assessment::includes(int week) const {
    return startWeek_ <= week && week <= deadlineWeek_;
}

void Assessment::addCriterion(const CriterionPtr& criterion) {
    if (!assesses(*criterion)) {
        criteria_.push_back(criterion);
    }
}

void Assessment::removeCriterion(const Criterion& criterion) {
    std::erase_if(criteria_, [&criterion](const auto& item) {
        return item->isSameAs(criterion);
    });
}

void Assessment::changeName(const std::string& name) {
    requireNotEmpty("The name of the assessment", name);
    name_ = name;
}

void Assessment::changeWeeks(int startWeek, int deadlineWeek) {
    if (startWeek > deadlineWeek) {
        throw InvalidInputException{
            "The start week of an assessment is after the deadline week."
        };
    }
    startWeek_ = startWeek;
    deadlineWeek_ = deadlineWeek;
}

const std::string& Assessment::name() const {
    return name_;
}

AssessmentKind Assessment::assessmentKind() const {
    return kind_;
}

int Assessment::startWeek() const {
    return startWeek_;
}

int Assessment::deadlineWeek() const {
    return deadlineWeek_;
}

const std::vector<CriterionPtr>& Assessment::criteria() const {
    return criteria_;
}

} // namespace icde::domain
