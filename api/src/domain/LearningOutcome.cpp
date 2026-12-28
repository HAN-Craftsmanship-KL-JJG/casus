// Pattern: Domain Model, a kind of CourseUnitPart.

#include "LearningOutcome.hpp"

#include <memory>
#include <string>
#include <utility>

#include "CourseUnit.hpp"
#include "CourseUnitPart.hpp"
#include "validation.hpp"

namespace icde::domain {

LearningOutcome::LearningOutcome(
    PartData data,
    int number,
    const std::string& description
)
    : CourseUnitPart(std::move(data)) {
    changeNumber(number);
    changeDescription(description);
}

void LearningOutcome::changeNumber(int number) {
    requirePositive("The number of the learning outcome", number);
    number_ = number;
}

void LearningOutcome::changeDescription(const std::string& description) {
    requireNotEmpty("The description of the learning outcome", description);
    description_ = description;
}

void LearningOutcome::reuseIn(CourseUnit& courseUnit) {
    courseUnit.reuse(
        std::static_pointer_cast<LearningOutcome>(shared_from_this())
    );
}

std::string LearningOutcome::kind() const {
    return "LEARNING_OUTCOME";
}

std::string LearningOutcome::title() const {
    return description_;
}

int LearningOutcome::number() const {
    return number_;
}

const std::string& LearningOutcome::description() const {
    return description_;
}

} // namespace icde::domain
