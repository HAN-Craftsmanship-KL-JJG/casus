// Pattern: Data Transfer Object, made from the Domain Model.

#include "courseUnitJson.hpp"

#include <json/value.h>

#include <algorithm>
#include <string>
#include <vector>

#include "Assessment.hpp"
#include "AssessmentKind.hpp"
#include "Copyable.hpp"
#include "CourseUnit.hpp"
#include "CourseUnitPart.hpp"
#include "Criterion.hpp"
#include "Dimension.hpp"
#include "LearningOutcome.hpp"
#include "Lesson.hpp"
#include "Level.hpp"
#include "OutcomeUnit.hpp"
#include "Planning.hpp"
#include "Rubric.hpp"

namespace icde::rest {

namespace {

using Criteria = std::vector<domain::CriterionPtr>;

// Each list starts as Json::arrayValue, because an empty list
// must be [] and not null.

// The fields that every part has.
Json::Value makePart(
    const domain::CourseUnit& courseUnit,
    const domain::CourseUnitPart& part
) {
    Json::Value json;
    json["id"] = part.id();
    json["shared"] = part.isShared();
    json["reused"] = std::ranges::any_of(
        courseUnit.listReusedParts(),
        [&part](const auto& reused) { return reused->isSameAs(part); }
    );
    return json;
}

// The name of the outcome unit with this learning outcome.
// Empty for a reused learning outcome, because its outcome unit is in
// another course unit.
std::string findOutcomeUnitName(
    const domain::CourseUnit& courseUnit,
    const domain::LearningOutcome& learningOutcome
) {
    for (const domain::OutcomeUnitPtr& outcomeUnit :
         courseUnit.outcomeUnits()) {
        if (std::ranges::any_of(
                outcomeUnit->learningOutcomes(),
                [&learningOutcome](const auto& own) {
                    return own->isSameAs(learningOutcome);
                }
            )) {
            return outcomeUnit->name();
        }
    }
    return "";
}

Json::Value makeCriterion(const domain::Criterion& criterion) {
    Json::Value json;
    json["code"] = criterion.code();
    json["name"] = criterion.name();
    json["weight"] = criterion.weight();
    json["minimumScore"] = criterion.minimumScore();
    json["explanation"] = criterion.explanation();
    json["levels"] = Json::Value{Json::arrayValue};
    for (const domain::LevelPtr& level : criterion.levels()) {
        Json::Value levelJson;
        levelJson["score"] = level->score();
        levelJson["description"] = level->description();
        json["levels"].append(levelJson);
    }
    json["learningOutcomeNumbers"] = Json::Value{Json::arrayValue};
    for (const auto& learningOutcome : criterion.learningOutcomes()) {
        json["learningOutcomeNumbers"].append(learningOutcome->number());
    }
    return json;
}

Json::Value makeCriterionCodes(const Criteria& criteria) {
    Json::Value codes{Json::arrayValue};
    for (const auto& criterion : criteria) {
        codes.append(criterion->code());
    }
    return codes;
}

Json::Value makeOutcomeUnits(const domain::CourseUnit& courseUnit) {
    Json::Value list{Json::arrayValue};
    for (const domain::OutcomeUnitPtr& outcomeUnit :
         courseUnit.outcomeUnits()) {
        Json::Value json;
        json["name"] = outcomeUnit->name();
        json["credits"] = outcomeUnit->credits();
        list.append(json);
    }
    return list;
}

Json::Value makeLearningOutcomes(const domain::CourseUnit& courseUnit) {
    Json::Value list{Json::arrayValue};
    for (const auto& learningOutcome : courseUnit.getLearningOutcomes()) {
        Json::Value json = makePart(courseUnit, *learningOutcome);
        json["number"] = learningOutcome->number();
        json["description"] = learningOutcome->description();
        json["outcomeUnitName"] =
            findOutcomeUnitName(courseUnit, *learningOutcome);
        list.append(json);
    }
    return list;
}

Json::Value makeDimensions(const domain::CourseUnit& courseUnit) {
    Json::Value list{Json::arrayValue};
    for (const domain::DimensionPtr& dimension :
         courseUnit.rubric().listDimensions()) {
        Json::Value json = makePart(courseUnit, *dimension);
        json["name"] = dimension->name();
        json["criteria"] = makeCriteria(dimension->criteria());
        list.append(json);
    }
    return list;
}

Json::Value makeLessons(const domain::CourseUnit& courseUnit) {
    Json::Value list{Json::arrayValue};
    for (const domain::LessonPtr& lesson : courseUnit.planning().getLessons()) {
        Json::Value json = makePart(courseUnit, *lesson);
        json["name"] = lesson->name();
        json["week"] = lesson->week();
        json["description"] = lesson->description();
        json["criterionCodes"] = makeCriterionCodes(lesson->criteria());
        list.append(json);
    }
    return list;
}

Json::Value makeAssessments(const domain::CourseUnit& courseUnit) {
    Json::Value list{Json::arrayValue};
    for (const domain::AssessmentPtr& assessment :
         courseUnit.planning().getAssessments()) {
        const bool isTest =
            assessment->assessmentKind() == domain::AssessmentKind::TEST;
        Json::Value json = makePart(courseUnit, *assessment);
        json["name"] = assessment->name();
        json["kind"] = isTest ? "TEST" : "ASSIGNMENT";
        json["startWeek"] = assessment->startWeek();
        json["deadlineWeek"] = assessment->deadlineWeek();
        json["criterionCodes"] = makeCriterionCodes(assessment->criteria());
        list.append(json);
    }
    return list;
}

} // namespace

Json::Value makeCourseUnitSummary(const domain::CourseUnit& courseUnit) {
    Json::Value json;
    json["code"] = courseUnit.code();
    json["name"] = courseUnit.name();
    json["credits"] = courseUnit.credits();
    json["numberOfWeeks"] = courseUnit.planning().numberOfWeeks();
    return json;
}

Json::Value makeCourseUnit(const domain::CourseUnit& courseUnit) {
    Json::Value json = makeCourseUnitSummary(courseUnit);
    json["outcomeUnits"] = makeOutcomeUnits(courseUnit);
    json["learningOutcomes"] = makeLearningOutcomes(courseUnit);
    json["dimensions"] = makeDimensions(courseUnit);
    json["lessons"] = makeLessons(courseUnit);
    json["assessments"] = makeAssessments(courseUnit);
    return json;
}

Json::Value makeCriteria(const std::vector<domain::CriterionPtr>& criteria) {
    Json::Value list{Json::arrayValue};
    for (const auto& criterion : criteria) {
        list.append(makeCriterion(*criterion));
    }
    return list;
}

Json::Value makeSharedPart(const domain::CourseUnitPart& part) {
    Json::Value json;
    json["id"] = part.id();
    json["kind"] = part.kind();
    json["name"] = part.title();
    // The user interface shows the button for a copy only when this is true.
    json["copyable"] = dynamic_cast<const domain::Copyable*>(&part) != nullptr;
    return json;
}

} // namespace icde::rest
