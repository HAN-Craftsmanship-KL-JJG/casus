// Pattern: Remote Facade, the endpoints of UC03.

#include "ManageRubricController.hpp"

#include <json/value.h>

#include <map>
#include <string>

#include "InvalidInputException.hpp"
#include "ManageRubricHandler.hpp"
#include "answer.hpp"

namespace icde::rest {

namespace {

// The levels of a criterion, with the description per score.
// A map keeps only one description per score, so a score that is there twice
// must be refused here. Otherwise a text of the user disappears.
std::map<int, std::string> readLevels(const Json::Value& criterion) {
    std::map<int, std::string> levels;
    for (const auto& level : readList(criterion, "levels")) {
        const int score = readNumber(level, "score");
        if (!levels.emplace(score, readText(level, "description")).second) {
            throw domain::InvalidInputException{
                "There are two levels with the score " + std::to_string(score) +
                "."
            };
        }
    }
    return levels;
}

} // namespace

ManageRubricController::ManageRubricController(
    application::ManageRubricHandler& handler
)
    : handler_(&handler) {}

void ManageRubricController::addDimension(
    const std::string& courseUnitCode,
    const Json::Value& message
) {
    const Json::Value& criterion = readObject(message, "criterion");
    handler_->addDimension(
        courseUnitCode,
        readKey(message, "name"),
        readKey(criterion, "code"),
        readText(criterion, "name"),
        readNumber(criterion, "weight"),
        readNumber(criterion, "minimumScore"),
        readText(criterion, "explanation"),
        readLevels(criterion),
        readNumbers(criterion, "learningOutcomeNumbers")
    );
}

void ManageRubricController::addCriterion(
    const std::string& courseUnitCode,
    const std::string& dimensionName,
    const Json::Value& message
) {
    handler_->addCriterion(
        courseUnitCode,
        dimensionName,
        readKey(message, "code"),
        readText(message, "name"),
        readNumber(message, "weight"),
        readNumber(message, "minimumScore"),
        readText(message, "explanation"),
        readLevels(message),
        readNumbers(message, "learningOutcomeNumbers")
    );
}

void ManageRubricController::changeCriterion(
    const std::string& courseUnitCode,
    const std::string& dimensionName,
    const std::string& criterionCode,
    const Json::Value& message
) {
    requireChanged(handler_->changeCriterion(
        courseUnitCode,
        dimensionName,
        criterionCode,
        readText(message, "field"),
        readText(message, "oldValue"),
        readText(message, "newValue")
    ));
}

void ManageRubricController::removeCriterion(
    const std::string& courseUnitCode,
    const std::string& dimensionName,
    const std::string& criterionCode
) {
    handler_->removeCriterion(courseUnitCode, dimensionName, criterionCode);
}

} // namespace icde::rest
