// Pattern: Service Layer and GRASP Controller, for UC01 and UC02 (K1).

#include "ManageCourseUnitHandler.hpp"

#include <charconv>
#include <memory>
#include <string>
#include <system_error>
#include <vector>

#include "CourseUnit.hpp"
#include "CourseUnitPart.hpp"
#include "CourseUnitRepository.hpp"
#include "InvalidInputException.hpp"
#include "LearningOutcome.hpp"
#include "NotFoundException.hpp"
#include "OutcomeUnit.hpp"
#include "Planning.hpp"
#include "Programme.hpp"
#include "ProgrammeRepository.hpp"
#include "findCourseUnit.hpp"

namespace icde::application {

namespace {

// changeField takes every value as text, so one operation
// works for every field.
// The domain wants a number for a number field, and this makes one.
int readNumber(const std::string& value) {
    int number = 0;
    const char* const end = std::to_address(value.end());
    const auto [readUntil, error] =
        std::from_chars(std::to_address(value.begin()), end, number);
    if (error != std::errc{} || readUntil != end) {
        throw domain::InvalidInputException{
            "\"" + value + "\" is not a whole number."
        };
    }
    return number;
}

domain::InvalidInputException unknownField(const std::string& field) {
    return domain::InvalidInputException{
        "The field " + field + " cannot be changed."
    };
}

domain::NotFoundException unknownProgramme(const std::string& programmeName) {
    return domain::NotFoundException{
        "The programme " + programmeName + " does not exist."
    };
}

// Only the course unit of origin may remove a part (BR7).
domain::CourseUnitPartPtr findOwnPart(
    const domain::CourseUnit& courseUnit,
    const std::string& partId
) {
    for (const auto& part : courseUnit.listOwnParts()) {
        if (part->id() == partId) {
            return part;
        }
    }
    if (courseUnit.findPart(partId)) {
        throw domain::InvalidInputException{
            "This part belongs to another course unit."
        };
    }
    throw domain::NotFoundException{
        "This course unit does not have this part."
    };
}

} // namespace

ManageCourseUnitHandler::ManageCourseUnitHandler(
    domain::ProgrammeRepository& programmes,
    domain::CourseUnitRepository& courseUnits
)
    : programmes_(&programmes), courseUnits_(&courseUnits) {}

std::vector<domain::CourseUnitPtr> ManageCourseUnitHandler::listCourseUnits(
    const std::string& programmeName
) const {
    if (!programmes_->find(programmeName)) {
        throw unknownProgramme(programmeName);
    }
    auto courseUnits = courseUnits_->findAll();
    std::erase_if(courseUnits, [&programmeName](const auto& courseUnit) {
        return courseUnit->programmeName() != programmeName;
    });
    return courseUnits;
}

domain::CourseUnitPtr ManageCourseUnitHandler::getCourseUnit(
    const std::string& courseUnitCode
) const {
    return findCourseUnit(*courseUnits_, courseUnitCode);
}

// The class diagram gives these parameters, and rest fills them
// by name from the JSON.
void ManageCourseUnitHandler::createCourseUnit(
    // NOLINTNEXTLINE(bugprone-easily-swappable-parameters)
    const std::string& programmeName,
    const std::string& code,
    const std::string& name,
    int credits,
    int numberOfWeeks,
    const std::string& outcomeUnitName,
    int outcomeUnitCredits
) {
    auto programme = programmes_->find(programmeName);
    if (!programme) {
        throw unknownProgramme(programmeName);
    }
    // The handler checks this, because a Programme knows only
    // its own course units.
    if (courseUnits_->find(code)) {
        throw domain::InvalidInputException{
            "The code " + code + " is already in use."
        };
    }
    const auto courseUnit = programme->createCourseUnit(
        code,
        name,
        credits,
        numberOfWeeks,
        outcomeUnitName,
        outcomeUnitCredits
    );
    courseUnits_->save(*courseUnit);
}

// The class diagram gives these parameters.
void ManageCourseUnitHandler::addOutcomeUnit(
    // NOLINTNEXTLINE(bugprone-easily-swappable-parameters)
    const std::string& courseUnitCode,
    const std::string& name,
    int credits
) {
    const auto courseUnit = findCourseUnit(*courseUnits_, courseUnitCode);
    static_cast<void>(courseUnit->addOutcomeUnit(name, credits));
    courseUnits_->save(*courseUnit);
}

// The class diagram gives these parameters.
void ManageCourseUnitHandler::addLearningOutcome(
    // NOLINTNEXTLINE(bugprone-easily-swappable-parameters)
    const std::string& courseUnitCode,
    const std::string& outcomeUnitName,
    int number,
    const std::string& description
) {
    const auto courseUnit = findCourseUnit(*courseUnits_, courseUnitCode);
    static_cast<void>(
        courseUnit->addLearningOutcome(outcomeUnitName, number, description)
    );
    courseUnits_->save(*courseUnit);
}

// Works for every kind of part, because each one is a CourseUnitPart
// (Polymorphism).
// The class diagram gives these parameters.
void ManageCourseUnitHandler::removePart(
    // NOLINTNEXTLINE(bugprone-easily-swappable-parameters)
    const std::string& courseUnitCode,
    const std::string& partId
) {
    const auto courseUnit = findCourseUnit(*courseUnits_, courseUnitCode);
    const domain::CourseUnitPartPtr part = findOwnPart(*courseUnit, partId);
    refuseWhenReused(*part);
    courseUnit->remove(*part);
    courseUnits_->removePart(*part);
}

// The handler checks BR13, because only the repository knows
// the other course units.
void ManageCourseUnitHandler::refuseWhenReused(
    const domain::CourseUnitPart& part
) const {
    if (courseUnits_->isReused(part.id())) {
        throw domain::InvalidInputException{
            "Another course unit reuses \"" + part.title() + "\"."
        };
    }
}

// The class diagram gives these parameters.
void ManageCourseUnitHandler::removeOutcomeUnit(
    // NOLINTNEXTLINE(bugprone-easily-swappable-parameters)
    const std::string& courseUnitCode,
    const std::string& outcomeUnitName
) {
    const auto courseUnit = findCourseUnit(*courseUnits_, courseUnitCode);
    const domain::OutcomeUnitPtr outcomeUnit =
        courseUnit->findOutcomeUnit(outcomeUnitName);
    // Checks the rules of BR8 and BR9, and throws when the outcome
    // unit does not exist.
    courseUnit->removeOutcomeUnit(outcomeUnitName);
    courseUnits_->removeOutcomeUnit(*outcomeUnit);
}

void ManageCourseUnitHandler::removeCourseUnit(
    const std::string& courseUnitCode
) {
    const auto courseUnit = findCourseUnit(*courseUnits_, courseUnitCode);
    for (const auto& part : courseUnit->listOwnParts()) {
        refuseWhenReused(*part);
    }
    courseUnits_->remove(*courseUnit);
}

// First the domain checks the new value with the same rules as
// for a new course unit.
// Then the repository changes only this field, so the changes
// of others stay (K8).
// The class diagram gives these parameters.
bool ManageCourseUnitHandler::changeCourseUnit(
    // NOLINTNEXTLINE(bugprone-easily-swappable-parameters)
    const std::string& courseUnitCode,
    const std::string& field,
    const std::string& oldValue,
    const std::string& newValue
) {
    const auto courseUnit = findCourseUnit(*courseUnits_, courseUnitCode);
    if (field == "name") {
        courseUnit->changeName(newValue);
    } else if (field == "credits") {
        courseUnit->changeCredits(readNumber(newValue));
    } else if (field == "numberOfWeeks") {
        courseUnit->planning().changeNumberOfWeeks(readNumber(newValue));
    } else {
        throw unknownField(field);
    }
    return courseUnits_->changeField(
        courseUnit->id(),
        "CourseUnit." + field,
        oldValue,
        newValue
    );
}

// The same steps as changeCourseUnit: the domain checks, and the
// repository changes one field (K8).
bool ManageCourseUnitHandler::changeLearningOutcome(
    // NOLINTNEXTLINE(bugprone-easily-swappable-parameters)
    const std::string& courseUnitCode,
    const std::string& partId,
    const std::string& field,
    const std::string& oldValue,
    const std::string& newValue
) {
    const auto courseUnit = findCourseUnit(*courseUnits_, courseUnitCode);
    const domain::LearningOutcomePtr learningOutcome =
        courseUnit->findOwnLearningOutcome(partId);
    if (!learningOutcome) {
        throw domain::NotFoundException{
            "This course unit has no learning outcome of its own with this id."
        };
    }
    if (field == "number") {
        courseUnit->changeLearningOutcomeNumber(
            *learningOutcome,
            readNumber(newValue)
        );
    } else if (field == "description") {
        learningOutcome->changeDescription(newValue);
    } else {
        throw unknownField(field);
    }
    return courseUnits_->changeField(
        learningOutcome->id(),
        "LearningOutcome." + field,
        oldValue,
        newValue
    );
}

} // namespace icde::application
