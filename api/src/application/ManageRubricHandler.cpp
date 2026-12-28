// Pattern: Service Layer and GRASP Controller, for UC03 (K1).

#include "ManageRubricHandler.hpp"

#include <map>
#include <string>
#include <vector>

#include "CourseUnit.hpp"
#include "CourseUnitRepository.hpp"
#include "Criterion.hpp"
#include "Dimension.hpp"
#include "NotFoundException.hpp"
#include "Rubric.hpp"
#include "fieldChange.hpp"
#include "findCourseUnit.hpp"
#include "refuseWhenReused.hpp"

namespace icde::application {

namespace {

// Only an own dimension, because a reused one belongs to another
// course unit (BR7).
domain::DimensionPtr findOwnDimension(
    const domain::CourseUnit& courseUnit,
    const std::string& name
) {
    auto dimension = courseUnit.rubric().findDimension(name);
    if (!dimension) {
        throw domain::NotFoundException{
            "The course unit has no dimension of its own with the name " +
            name + "."
        };
    }
    return dimension;
}

domain::CriterionPtr findCriterion(
    const domain::Dimension& dimension,
    const std::string& code
) {
    auto criterion = dimension.findCriterion(code);
    if (!criterion) {
        throw domain::NotFoundException{
            "The dimension " + dimension.name() +
            " has no criterion with the code " + code + "."
        };
    }
    return criterion;
}

} // namespace

ManageRubricHandler::ManageRubricHandler(
    domain::CourseUnitRepository& courseUnits
)
    : courseUnits_(&courseUnits) {}

// The class diagram gives these parameters, and rest fills them
// by name from the JSON.
void ManageRubricHandler::addDimension(
    // NOLINTNEXTLINE(bugprone-easily-swappable-parameters)
    const std::string& courseUnitCode,
    const std::string& name,
    const std::string& criterionCode,
    const std::string& criterionName,
    // NOLINTNEXTLINE(bugprone-easily-swappable-parameters)
    int weight,
    int minimumScore,
    const std::string& explanation,
    const std::map<int, std::string>& levels,
    const std::vector<int>& learningOutcomeNumbers
) {
    const auto courseUnit = findCourseUnit(*courseUnits_, courseUnitCode);
    static_cast<void>(courseUnit->rubric().addDimension(
        name,
        criterionCode,
        criterionName,
        weight,
        minimumScore,
        explanation,
        levels,
        courseUnit->findLearningOutcomes(learningOutcomeNumbers)
    ));
    courseUnits_->save(*courseUnit);
}

// The class diagram gives these parameters.
void ManageRubricHandler::addCriterion(
    // NOLINTNEXTLINE(bugprone-easily-swappable-parameters)
    const std::string& courseUnitCode,
    const std::string& dimensionName,
    const std::string& code,
    const std::string& name,
    // NOLINTNEXTLINE(bugprone-easily-swappable-parameters)
    int weight,
    int minimumScore,
    const std::string& explanation,
    const std::map<int, std::string>& levels,
    const std::vector<int>& learningOutcomeNumbers
) {
    const auto courseUnit = findCourseUnit(*courseUnits_, courseUnitCode);
    const auto dimension = findOwnDimension(*courseUnit, dimensionName);
    courseUnit->rubric().requireFreeCriterionCode(code);
    static_cast<void>(dimension->addCriterion(
        code,
        name,
        weight,
        minimumScore,
        explanation,
        levels,
        courseUnit->findLearningOutcomes(learningOutcomeNumbers)
    ));
    courseUnits_->save(*courseUnit);
}

// The class diagram gives these parameters.
void ManageRubricHandler::removeCriterion(
    // NOLINTNEXTLINE(bugprone-easily-swappable-parameters)
    const std::string& courseUnitCode,
    const std::string& dimensionName,
    const std::string& code
) {
    const auto courseUnit = findCourseUnit(*courseUnits_, courseUnitCode);
    const auto dimension = findOwnDimension(*courseUnit, dimensionName);
    const auto criterion = findCriterion(*dimension, code);
    refuseWhenReused(*courseUnits_, *dimension);
    dimension->removeCriterion(code);
    courseUnits_->removeCriterion(*criterion);
}

// First the domain checks the new value with the same rules as
// for a new criterion.
// Then the repository changes only this field, so the changes
// of others stay (K8).
bool ManageRubricHandler::changeCriterion(
    // NOLINTNEXTLINE(bugprone-easily-swappable-parameters)
    const std::string& courseUnitCode,
    const std::string& dimensionName,
    const std::string& code,
    const std::string& field,
    const std::string& oldValue,
    const std::string& newValue
) {
    const auto courseUnit = findCourseUnit(*courseUnits_, courseUnitCode);
    const auto dimension = findOwnDimension(*courseUnit, dimensionName);
    const auto criterion = findCriterion(*dimension, code);
    if (field == "name") {
        criterion->changeName(newValue);
    } else if (field == "weight") {
        criterion->changeWeight(toNumber(newValue));
    } else if (field == "minimumScore") {
        criterion->changeMinimumScore(toNumber(newValue));
    } else if (field == "explanation") {
        criterion->changeExplanation(newValue);
    } else {
        throw unknownField(field);
    }
    return courseUnits_->changeField(
        criterion->id(),
        "Criterion." + field,
        oldValue,
        newValue
    );
}

} // namespace icde::application
