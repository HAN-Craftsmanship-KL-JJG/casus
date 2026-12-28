// Pattern: Domain Model, Creator of its outcome units, rubric and planning
// (K7).
// Pattern: Identity Field for the id.

#include "CourseUnit.hpp"

#include <algorithm>
#include <iterator>
#include <memory>
#include <set>
#include <string>
#include <utility>
#include <vector>

#include "Assessment.hpp"
#include "CourseUnitPart.hpp"
#include "Coverage.hpp"
#include "Dimension.hpp"
#include "InvalidInputException.hpp"
#include "LearningOutcome.hpp"
#include "Lesson.hpp"
#include "NotFoundException.hpp"
#include "OutcomeUnit.hpp"
#include "Planning.hpp"
#include "Rubric.hpp"
#include "validation.hpp"

namespace icde::domain {

namespace {

NotFoundException unknownOutcomeUnit(const std::string& name) {
    return NotFoundException{
        "The course unit has no outcome unit with the name " + name + "."
    };
}

// The items for which the test gives true, in the same order.
template <typename T, typename Test>
std::vector<T> keepIf(const std::vector<T>& items, const Test& test) {
    std::vector<T> kept;
    std::ranges::copy_if(items, std::back_inserter(kept), test);
    return kept;
}

} // namespace

CourseUnit::CourseUnit(
    CourseUnitData data,
    std::vector<OutcomeUnitPtr> outcomeUnits,
    CourseUnitParts parts
)
    : id_(std::move(data.id)), code_(std::move(data.code)),
      programmeName_(std::move(data.programmeName)),
      outcomeUnits_(std::move(outcomeUnits)),
      rubric_(
          std::make_shared<Rubric>(
              std::move(parts.dimensions),
              std::move(parts.reusedDimensions)
          )
      ),
      planning_(
          std::make_shared<Planning>(
              data.numberOfWeeks,
              std::move(parts.planning)
          )
      ),
      reused_(std::move(parts.reusedLearningOutcomes)) {
    requireNotEmpty("The code", code_);
    changeName(data.name);
    changeCredits(data.credits);
}

OutcomeUnitPtr CourseUnit::addOutcomeUnit(
    const std::string& name,
    int credits
) {
    // A course unit finds an outcome unit by its name, so each name
    // can be there only once.
    if (findOutcomeUnit(name)) {
        throw InvalidInputException{
            "The course unit already has an outcome unit with the name " +
            name + "."
        };
    }
    auto outcomeUnit = std::make_shared<OutcomeUnit>("", credits, name);
    outcomeUnits_.push_back(outcomeUnit);
    return outcomeUnit;
}

void CourseUnit::removeOutcomeUnit(const std::string& name) {
    const auto outcomeUnit = findOutcomeUnit(name);
    if (!outcomeUnit) {
        throw unknownOutcomeUnit(name);
    }
    if (outcomeUnits_.size() == 1) {
        throw InvalidInputException{
            "A course unit has at least one outcome unit."
        };
    }
    if (!outcomeUnit->learningOutcomes().empty()) {
        throw InvalidInputException{
            "The outcome unit still has learning outcomes."
        };
    }
    std::erase(outcomeUnits_, outcomeUnit);
}

LearningOutcomePtr CourseUnit::addLearningOutcome(
    const std::string& outcomeUnitName,
    int number,
    const std::string& description
) {
    const auto outcomeUnit = findOutcomeUnit(outcomeUnitName);
    if (!outcomeUnit) {
        throw unknownOutcomeUnit(outcomeUnitName);
    }
    requireFreeNumber(number);
    return outcomeUnit->addLearningOutcome(number, description);
}

void CourseUnit::changeLearningOutcomeNumber(
    LearningOutcome& learningOutcome,
    int number
) const {
    if (number != learningOutcome.number()) {
        requireFreeNumber(number);
    }
    learningOutcome.changeNumber(number);
}

// CourseUnit checks this, because it is the only class that knows the
// learning outcomes of all outcome units (Information Expert).
// The reused ones count too: they are also part of the course unit (BR9).
void CourseUnit::requireFreeNumber(int number) const {
    if (std::ranges::any_of(getLearningOutcomes(), [number](const auto& item) {
            return item->number() == number;
        })) {
        throw InvalidInputException{
            "The course unit already has a learning outcome with the number " +
            std::to_string(number) + "."
        };
    }
}

void CourseUnit::reuse(const LearningOutcomePtr& learningOutcome) {
    requireFreeNumber(learningOutcome->number());
    reused_.push_back(learningOutcome);
}

// Rubric and Planning remove from their own lists and tell if they had the
// part, so there is no if per kind of part here (K9).
void CourseUnit::remove(const CourseUnitPart& part) {
    requireNoCriterionNeeds(part);
    requireNoReusedPartNeeds(part);
    if (!removeLearningOutcome(part) && !rubric_->remove(part) &&
        !planning_->remove(part)) {
        throw NotFoundException{"This course unit does not have this part."};
    }
}

// A criterion tests at least one learning outcome, see the domain model.
void CourseUnit::requireNoCriterionNeeds(const CourseUnitPart& part) const {
    for (const auto& criterion : rubric_->getCriteria()) {
        const auto& tested = criterion->learningOutcomes();
        if (tested.size() == 1 && tested.front()->isSameAs(part)) {
            throw InvalidInputException{
                "Criterion " + criterion->code() +
                " tests only this learning outcome."
            };
        }
    }
}

// The criteria of a reused lesson or assessment belong to the other course
// unit, so this course unit cannot take them away (BR7).
void CourseUnit::requireNoReusedPartNeeds(const CourseUnitPart& part) const {
    const auto refuse = [](const std::string& name) {
        throw InvalidInputException{
            "\"" + name + "\" uses a criterion of this part. Remove \"" + name +
            "\" from the course unit first."
        };
    };
    for (const auto& criterion : rubric_->getCriteriaOf(part)) {
        for (const auto& lesson : planning_->reusedLessons()) {
            if (lesson->covers(*criterion)) {
                refuse(lesson->name());
            }
        }
        for (const auto& assessment : planning_->reusedAssessments()) {
            if (assessment->assesses(*criterion)) {
                refuse(assessment->name());
            }
        }
    }
}

bool CourseUnit::removeLearningOutcome(const CourseUnitPart& part) {
    const bool wasReused = std::erase_if(reused_, [&part](const auto& item) {
                               return item->isSameAs(part);
                           }) != 0;
    return wasReused ||
           std::ranges::any_of(outcomeUnits_, [&part](const auto& unit) {
               return unit->remove(part);
           });
}

// Rubric and Planning search their own lists, so no other class knows those
// (information hiding, K9).
bool CourseUnit::contains(const CourseUnitPart& part) const {
    return std::ranges::any_of(
               getLearningOutcomes(),
               [&part](const auto& item) { return item->isSameAs(part); }
           ) ||
           rubric_->contains(part) || planning_->contains(part);
}

CourseUnitPartPtr CourseUnit::findPart(const std::string& partId) const {
    for (const auto& learningOutcome : getLearningOutcomes()) {
        if (learningOutcome->id() == partId) {
            return learningOutcome;
        }
    }
    if (auto dimension = rubric_->findPart(partId)) {
        return dimension;
    }
    return planning_->findPart(partId);
}

std::vector<LearningOutcomePtr> CourseUnit::findLearningOutcomes(
    const std::vector<int>& numbers
) const {
    const auto all = getLearningOutcomes();
    std::vector<LearningOutcomePtr> found;
    // A set, so a number that the user gives twice counts once.
    for (const int number : std::set<int>{numbers.begin(), numbers.end()}) {
        const auto match =
            std::ranges::find_if(all, [number](const auto& item) {
                return item->number() == number;
            });
        if (match == all.end()) {
            throw InvalidInputException{
                "The course unit has no learning outcome with the number " +
                std::to_string(number) + "."
            };
        }
        found.push_back(*match);
    }
    return found;
}

std::vector<LearningOutcomePtr> CourseUnit::getLearningOutcomes() const {
    std::vector<LearningOutcomePtr> all;
    for (const auto& outcomeUnit : outcomeUnits_) {
        all.insert(
            all.end(),
            outcomeUnit->learningOutcomes().begin(),
            outcomeUnit->learningOutcomes().end()
        );
    }
    all.insert(all.end(), reused_.begin(), reused_.end());
    return all;
}

// CourseUnit makes the coverages, because through its rubric and planning it
// knows everything that a coverage needs (Information Expert, Creator).
std::vector<Coverage> CourseUnit::determineCoverage() const {
    const auto learningOutcomes = getLearningOutcomes();
    const auto criteria = rubric_->getCriteria();
    const auto assessments = planning_->getAssessments();
    const auto lessons = planning_->getLessons();

    std::vector<Coverage> coverages;
    coverages.reserve(learningOutcomes.size());
    for (const auto& learningOutcome : learningOutcomes) {
        const auto testing =
            keepIf(criteria, [&learningOutcome](const auto& criterion) {
                return criterion->tests(*learningOutcome);
            });
        // any_of, so an assessment with two of the criteria counts once.
        const auto assessing =
            keepIf(assessments, [&testing](const auto& assessment) {
                return std::ranges::any_of(testing, [&](const auto& criterion) {
                    return assessment->assesses(*criterion);
                });
            });
        const auto covering = keepIf(lessons, [&testing](const auto& lesson) {
            return std::ranges::any_of(testing, [&](const auto& criterion) {
                return lesson->covers(*criterion);
            });
        });
        coverages.emplace_back(learningOutcome, testing, assessing, covering);
    }
    return coverages;
}

void CourseUnit::changeName(const std::string& name) {
    requireNotEmpty("The name", name);
    name_ = name;
}

void CourseUnit::changeCredits(int credits) {
    requirePositive("The number of credits", credits);
    credits_ = credits;
}

OutcomeUnitPtr CourseUnit::findOutcomeUnit(const std::string& name) const {
    const auto found =
        std::ranges::find_if(outcomeUnits_, [&name](const auto& outcomeUnit) {
            return outcomeUnit->name() == name;
        });
    return found == outcomeUnits_.end() ? nullptr : *found;
}

LearningOutcomePtr CourseUnit::findOwnLearningOutcome(
    const std::string& partId
) const {
    for (const auto& outcomeUnit : outcomeUnits_) {
        for (const auto& learningOutcome : outcomeUnit->learningOutcomes()) {
            if (learningOutcome->id() == partId) {
                return learningOutcome;
            }
        }
    }
    return nullptr;
}

std::vector<CourseUnitPartPtr> CourseUnit::listOwnParts() const {
    std::vector<CourseUnitPartPtr> parts;
    for (const auto& outcomeUnit : outcomeUnits_) {
        std::ranges::copy(
            outcomeUnit->learningOutcomes(),
            std::back_inserter(parts)
        );
    }
    std::ranges::copy(rubric_->ownDimensions(), std::back_inserter(parts));
    std::ranges::copy(planning_->ownLessons(), std::back_inserter(parts));
    std::ranges::copy(planning_->ownAssessments(), std::back_inserter(parts));
    return parts;
}

std::vector<CourseUnitPartPtr> CourseUnit::listReusedParts() const {
    std::vector<CourseUnitPartPtr> parts;
    std::ranges::copy(reused_, std::back_inserter(parts));
    std::ranges::copy(rubric_->reusedDimensions(), std::back_inserter(parts));
    std::ranges::copy(planning_->reusedLessons(), std::back_inserter(parts));
    std::ranges::copy(
        planning_->reusedAssessments(),
        std::back_inserter(parts)
    );
    return parts;
}

const std::string& CourseUnit::id() const {
    return id_;
}

const std::string& CourseUnit::code() const {
    return code_;
}

const std::string& CourseUnit::name() const {
    return name_;
}

const std::string& CourseUnit::programmeName() const {
    return programmeName_;
}

int CourseUnit::credits() const {
    return credits_;
}

const std::vector<OutcomeUnitPtr>& CourseUnit::outcomeUnits() const {
    return outcomeUnits_;
}

Rubric& CourseUnit::rubric() {
    return *rubric_;
}

const Rubric& CourseUnit::rubric() const {
    return *rubric_;
}

Planning& CourseUnit::planning() {
    return *planning_;
}

const Planning& CourseUnit::planning() const {
    return *planning_;
}

} // namespace icde::domain
