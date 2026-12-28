// Pattern: Domain Model, a kind of CourseUnitPart.

#include "Dimension.hpp"

#include <algorithm>
#include <map>
#include <memory>
#include <string>
#include <utility>
#include <vector>

#include "CourseUnit.hpp"
#include "CourseUnitPart.hpp"
#include "Criterion.hpp"
#include "InvalidInputException.hpp"
#include "LearningOutcome.hpp"
#include "Level.hpp"
#include "NotFoundException.hpp"
#include "Rubric.hpp"
#include "validation.hpp"

namespace icde::domain {

Dimension::Dimension(
    PartData data,
    std::string name,
    std::vector<CriterionPtr> criteria
)
    : CourseUnitPart(std::move(data)), name_(std::move(name)),
      criteria_(std::move(criteria)) {}

void Dimension::reuseIn(CourseUnit& courseUnit) {
    courseUnit.rubric().reuse(
        std::static_pointer_cast<Dimension>(shared_from_this())
    );
}

std::string Dimension::kind() const {
    return "DIMENSION";
}

std::string Dimension::title() const {
    return name_;
}

const std::string& Dimension::name() const {
    return name_;
}

const std::vector<CriterionPtr>& Dimension::criteria() const {
    return criteria_;
}

// The dimension makes the criterion, because it holds the criteria
// (Creator, design choice K7).
CriterionPtr Dimension::addCriterion(
    const std::string& code,
    const std::string& name,
    int weight,
    int minimumScore,
    const std::string& explanation,
    const std::map<int, std::string>& levels,
    const std::vector<LearningOutcomePtr>& learningOutcomes
) {
    requireNotEmpty("The code of the criterion", code);
    if (levels.empty()) {
        throw InvalidInputException{"A criterion has at least one level."};
    }
    if (learningOutcomes.empty()) {
        throw InvalidInputException{
            "A criterion tests at least one learning outcome."
        };
    }
    std::vector<LevelPtr> newLevels;
    for (const auto& [score, description] : levels) {
        requirePositive("The score of a level", score);
        requireNotEmpty("The description of a level", description);
        newLevels.push_back(std::make_shared<Level>(score, description));
    }
    auto criterion = std::make_shared<Criterion>(CriterionData{
        .id = "",
        .code = code,
        .name = name,
        .weight = weight,
        .minimumScore = minimumScore,
        .explanation = explanation,
        .levels = std::move(newLevels),
        .learningOutcomes = learningOutcomes,
    });
    // The same checks as for a change, so each rule is in one place.
    criterion->changeName(name);
    criterion->changeWeight(weight);
    criterion->changeMinimumScore(minimumScore);
    criteria_.push_back(criterion);
    return criterion;
}

void Dimension::removeCriterion(const std::string& code) {
    const auto criterion = findCriterion(code);
    if (!criterion) {
        throw NotFoundException{
            "The dimension has no criterion with the code " + code + "."
        };
    }
    if (criteria_.size() == 1) {
        throw InvalidInputException{"A dimension has at least one criterion."};
    }
    std::erase(criteria_, criterion);
}

CriterionPtr Dimension::findCriterion(const std::string& code) const {
    const auto found =
        std::ranges::find_if(criteria_, [&code](const auto& criterion) {
            return criterion->code() == code;
        });
    return found == criteria_.end() ? nullptr : *found;
}

} // namespace icde::domain
