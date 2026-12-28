// Pattern: Domain Model, the base class of the four kinds of part
// (Polymorphism, K6).
// Pattern: Identity Field for the id.

#include "CourseUnitPart.hpp"

#include <string>
#include <utility>

namespace icde::domain {

CourseUnitPart::CourseUnitPart(PartData data)
    : id_(std::move(data.id)), shared_(data.shared) {}

void CourseUnitPart::share() {
    shared_ = true;
}

const std::string& CourseUnitPart::id() const {
    return id_;
}

bool CourseUnitPart::isShared() const {
    return shared_;
}

bool CourseUnitPart::isSameAs(const CourseUnitPart& other) const {
    // Two new parts both have an empty id, but they are not the same part.
    return this == &other || (!id_.empty() && id_ == other.id_);
}

} // namespace icde::domain
