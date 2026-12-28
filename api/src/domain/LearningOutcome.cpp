// Pattern: Domain Model, a kind of CourseUnitPart.

#include "LearningOutcome.hpp"

#include <memory>
#include <string>
#include <utility>

#include "CourseUnit.hpp"
#include "CourseUnitPart.hpp"

namespace icde::domain {

LearningOutcome::LearningOutcome(
    PartData data,
    int number,
    std::string description
)
    : CourseUnitPart(std::move(data)), number_(number),
      description_(std::move(description)) {}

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
