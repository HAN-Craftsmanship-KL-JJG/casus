// Pattern: Service Layer and GRASP Controller, for UC07 (K1).

#include "ReusePartHandler.hpp"

#include <memory>
#include <string>
#include <vector>

#include "Copyable.hpp"
#include "CourseUnitPart.hpp"
#include "CourseUnitRepository.hpp"
#include "InvalidInputException.hpp"
#include "NotFoundException.hpp"
#include "findCourseUnit.hpp"

namespace icde::application {

ReusePartHandler::ReusePartHandler(domain::CourseUnitRepository& courseUnits)
    : courseUnits_(&courseUnits) {}

std::vector<domain::CourseUnitPartPtr> ReusePartHandler::getSharedParts(
    const std::string& courseUnitCode
) const {
    const auto courseUnit = findCourseUnit(*courseUnits_, courseUnitCode);
    auto parts = courseUnits_->findSharedParts();
    std::erase_if(parts, [&courseUnit](const auto& part) {
        return courseUnit->contains(*part);
    });
    return parts;
}

// The class diagram gives these parameters.
void ReusePartHandler::reusePart(
    // NOLINTNEXTLINE(bugprone-easily-swappable-parameters)
    const std::string& courseUnitCode,
    const std::string& partId
) {
    const auto courseUnit = findCourseUnit(*courseUnits_, courseUnitCode);
    const auto part = findShared(partId);
    // The list of step 2 leaves these out, but it can be old when two
    // developers work together.
    // The course unit has what the user wants, so this is no mistake.
    if (courseUnit->contains(*part)) {
        return;
    }
    // The part chooses the list it belongs in, so there is no if per kind
    // here (Polymorphism).
    // It throws when the part breaks a rule of the course unit, and then
    // nothing is saved (flow 4B, K10).
    part->reuseIn(*courseUnit);
    courseUnits_->save(*courseUnit);
}

// The class diagram gives these parameters.
void ReusePartHandler::copyPart(
    // NOLINTNEXTLINE(bugprone-easily-swappable-parameters)
    const std::string& courseUnitCode,
    const std::string& partId
) {
    const auto courseUnit = findCourseUnit(*courseUnits_, courseUnitCode);
    // Asks for the ability to copy, not for the kind.
    // Only lesson and assessment implement Copyable, so the other kinds need no
    // operation that always fails (Interface Segregation Principle, Liskov
    // Substitution Principle).
    const auto part =
        std::dynamic_pointer_cast<domain::Copyable>(findShared(partId));
    if (!part) {
        throw domain::InvalidInputException{
            "Only a lesson or an assessment can be copied."
        };
    }
    static_cast<void>(part->copyTo(courseUnit->planning()));
    courseUnits_->save(*courseUnit);
}

// The class diagram gives these parameters.
void ReusePartHandler::removeReusedPart(
    // NOLINTNEXTLINE(bugprone-easily-swappable-parameters)
    const std::string& courseUnitCode,
    const std::string& partId
) {
    const auto courseUnit = findCourseUnit(*courseUnits_, courseUnitCode);
    for (const auto& part : courseUnit->listReusedParts()) {
        if (part->id() == partId) {
            // The same operation as for an own part, so the same rules hold
            // (K11).
            courseUnit->remove(*part);
            courseUnits_->removeReusedPart(*courseUnit, *part);
            return;
        }
    }
    throw domain::NotFoundException{
        "This course unit does not reuse this part."
    };
}

domain::CourseUnitPartPtr ReusePartHandler::findShared(
    const std::string& partId
) const {
    auto part = courseUnits_->findSharedPart(partId);
    if (!part) {
        throw domain::NotFoundException{
            "The shared part does not exist any more."
        };
    }
    return part;
}

} // namespace icde::application
