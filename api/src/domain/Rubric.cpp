// Pattern: Domain Model, Pure Fabrication that takes the dimensions out of
// CourseUnit (K9).

#include "Rubric.hpp"

#include <algorithm>
#include <cstddef>
#include <map>
#include <memory>
#include <set>
#include <string>
#include <utility>
#include <vector>

#include "CourseUnitPart.hpp"
#include "Criterion.hpp"
#include "Dimension.hpp"
#include "InvalidInputException.hpp"
#include "LearningOutcome.hpp"
#include "validation.hpp"

namespace icde::domain {

Rubric::Rubric(
    std::vector<DimensionPtr> dimensions,
    std::vector<DimensionPtr> reused
)
    : dimensions_(std::move(dimensions)), reused_(std::move(reused)) {}

// The rubric makes the dimension with its first criterion, so a dimension
// always has at least one (Creator, design choice K7).
// The class diagram gives these parameters.
DimensionPtr Rubric::addDimension(
    // NOLINTNEXTLINE(bugprone-easily-swappable-parameters)
    const std::string& name,
    const std::string& criterionCode,
    const std::string& criterionName,
    int weight,
    int minimumScore,
    const std::string& explanation,
    const std::map<int, std::string>& levels,
    const std::vector<LearningOutcomePtr>& learningOutcomes
) {
    requireNotEmpty("The name of the dimension", name);
    if (findDimension(name)) {
        throw InvalidInputException{
            "The course unit already has a dimension with the name " + name +
            "."
        };
    }
    requireFreeCriterionCode(criterionCode);
    auto dimension = std::make_shared<Dimension>(
        PartData{},
        name,
        std::vector<CriterionPtr>{}
    );
    static_cast<void>(dimension->addCriterion(
        criterionCode,
        criterionName,
        weight,
        minimumScore,
        explanation,
        levels,
        learningOutcomes
    ));
    dimensions_.push_back(dimension);
    return dimension;
}

// The rubric checks this, because a dimension knows only its own criteria
// (Information Expert).
void Rubric::requireFreeCriterionCode(const std::string& code) const {
    if (std::ranges::any_of(getCriteria(), [&code](const auto& criterion) {
            return criterion->code() == code;
        })) {
        throw InvalidInputException{
            "The course unit already has a criterion with the code " + code +
            "."
        };
    }
}

void Rubric::reuse(const DimensionPtr& dimension) {
    for (const auto& criterion : dimension->criteria()) {
        requireFreeCriterionCode(criterion->code());
    }
    reused_.push_back(dimension);
}

bool Rubric::remove(const CourseUnitPart& part) {
    const auto match = [&part](const auto& item) {
        return item->isSameAs(part);
    };
    std::size_t deleted = 0;
    deleted += std::erase_if(dimensions_, match);
    deleted += std::erase_if(reused_, match);
    return deleted != 0;
}

bool Rubric::contains(const CourseUnitPart& part) const {
    const auto match = [&part](const auto& item) {
        return item->isSameAs(part);
    };
    return std::ranges::any_of(dimensions_, match) ||
           std::ranges::any_of(reused_, match);
}

CourseUnitPartPtr Rubric::findPart(const std::string& partId) const {
    for (const auto& dimension : listDimensions()) {
        if (dimension->id() == partId) {
            return dimension;
        }
    }
    return nullptr;
}

DimensionPtr Rubric::findDimension(const std::string& name) const {
    const auto found =
        std::ranges::find_if(dimensions_, [&name](const auto& dimension) {
            return dimension->name() == name;
        });
    return found == dimensions_.end() ? nullptr : *found;
}

std::vector<CriterionPtr> Rubric::findCriteria(
    const std::vector<std::string>& codes
) const {
    const auto all = getCriteria();
    std::vector<CriterionPtr> found;
    // A set, so a code that the user gives twice counts once.
    for (const auto& code : std::set<std::string>{codes.begin(), codes.end()}) {
        const auto match =
            std::ranges::find_if(all, [&code](const auto& criterion) {
                return criterion->code() == code;
            });
        if (match == all.end()) {
            throw InvalidInputException{
                "The course unit has no criterion with the code " + code + "."
            };
        }
        found.push_back(*match);
    }
    return found;
}

void Rubric::requireCriteria(const std::vector<CriterionPtr>& criteria) const {
    const auto all = getCriteria();
    for (const auto& criterion : criteria) {
        if (std::ranges::none_of(all, [&criterion](const auto& item) {
                return item->isSameAs(*criterion);
            })) {
            throw InvalidInputException{
                "The part uses criterion " + criterion->code() +
                " of its own course unit. Reuse the dimension of that "
                "criterion first."
            };
        }
    }
}

std::vector<CriterionPtr> Rubric::getCriteria() const {
    std::vector<CriterionPtr> criteria;
    for (const auto& dimension : listDimensions()) {
        criteria.insert(
            criteria.end(),
            dimension->criteria().begin(),
            dimension->criteria().end()
        );
    }
    return criteria;
}

std::vector<CriterionPtr> Rubric::getCriteriaOf(
    const CourseUnitPart& part
) const {
    for (const auto& dimension : listDimensions()) {
        if (dimension->isSameAs(part)) {
            return dimension->criteria();
        }
    }
    return {};
}

std::vector<DimensionPtr> Rubric::listDimensions() const {
    auto all = dimensions_;
    all.insert(all.end(), reused_.begin(), reused_.end());
    return all;
}

const std::vector<DimensionPtr>& Rubric::ownDimensions() const {
    return dimensions_;
}

const std::vector<DimensionPtr>& Rubric::reusedDimensions() const {
    return reused_;
}

} // namespace icde::domain
