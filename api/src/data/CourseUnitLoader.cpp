// Pattern: Data Mapper and Identity Map, from rows to course units.

#include "CourseUnitLoader.hpp"

#include <drogon/orm/DbClient.h>
#include <drogon/orm/Result.h>
#include <drogon/orm/Row.h>

#include <map>
#include <memory>
#include <string>
#include <vector>

#include "Assessment.hpp"
#include "AssessmentKind.hpp"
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
#include "joinTexts.hpp"

namespace icde::data {

namespace {

// Objects of one kind, by the id of the object they belong to.
template <typename T>
using PerOwner = std::map<std::string, std::vector<std::shared_ptr<T>>>;

std::string text(const drogon::orm::Row& row, const char* column) {
    return row.at(column).as<std::string>();
}

int number(const drogon::orm::Row& row, const char* column) {
    return row.at(column).as<int>();
}

// Drogon cannot send a list as a parameter.
// So a query gets the ids as one text, and string_to_array splits it.
// The ids come from the database, so they never contain a comma.
std::string asList(const std::vector<std::string>& ids) {
    return domain::joinTexts(ids, ",");
}

// The ids in one column of all rows, as one text for the next query.
std::string idList(const drogon::orm::Result& rows, const char* column) {
    std::vector<std::string> ids;
    for (const auto& row : rows) {
        ids.push_back(text(row, column));
    }
    return asList(ids);
}

domain::PartData partData(const drogon::orm::Row& row) {
    return {.id = text(row, "part_id"), .shared = row.at("shared").as<bool>()};
}

} // namespace

// Everything that belongs to one course unit.
// The constructor of CourseUnit needs it complete, so it is
// collected here first.
struct CourseUnitLoader::Contents {
    std::vector<domain::OutcomeUnitPtr> outcomeUnits;
    std::vector<domain::LearningOutcomePtr> reusedLearningOutcomes;
    std::vector<domain::DimensionPtr> dimensions;
    std::vector<domain::DimensionPtr> reusedDimensions;
    domain::PlanningData planning;
};

CourseUnitLoader::CourseUnitLoader(drogon::orm::DbClient& database)
    : database_(&database) {}

std::vector<domain::CourseUnitPtr> CourseUnitLoader::loadCourseUnits(
    const drogon::orm::Result& rows
) {
    auto contents = loadContents(idList(rows, "course_unit_id"));

    std::vector<domain::CourseUnitPtr> courseUnits;
    for (const auto& row : rows) {
        const std::string courseUnitId = text(row, "course_unit_id");
        const Contents& content = contents[courseUnitId];
        courseUnits.push_back(
            std::make_shared<domain::CourseUnit>(
                domain::CourseUnitData{
                    .id = courseUnitId,
                    .code = text(row, "code"),
                    .name = text(row, "name"),
                    .programmeName = text(row, "programme_name"),
                    .credits = number(row, "credits"),
                },
                content.outcomeUnits,
                std::make_shared<domain::Rubric>(
                    content.dimensions,
                    content.reusedDimensions
                ),
                std::make_shared<domain::Planning>(
                    number(row, "number_of_weeks"),
                    content.planning
                ),
                content.reusedLearningOutcomes
            )
        );
    }
    return courseUnits;
}

// The contents of each course unit, by the id of the course unit.
std::map<std::string, CourseUnitLoader::Contents>
CourseUnitLoader::loadContents(const std::string& courseUnitIds) {
    // Which part belongs where.
    // The owner of an own learning outcome is its outcome unit.
    // The owner of every other part is the course unit.
    const auto places = database_->execSqlSync(
        R"(WITH wanted AS (
               SELECT unnest(string_to_array($1, ',')::uuid[]) AS course_unit_id
           )
           SELECT
               outcome_unit_id AS owner,
               part_id,
               false AS reused,
               number AS position
           FROM learning_outcome
           JOIN outcome_unit USING (outcome_unit_id)
           JOIN wanted USING (course_unit_id)
           UNION ALL
           SELECT course_unit_id, part_id, false, 0
           FROM dimension JOIN wanted USING (course_unit_id)
           UNION ALL
           SELECT course_unit_id, part_id, false, week
           FROM lesson JOIN wanted USING (course_unit_id)
           UNION ALL
           SELECT course_unit_id, part_id, false, start_week
           FROM assessment JOIN wanted USING (course_unit_id)
           UNION ALL
           SELECT course_unit_id, part_id, true, 0
           FROM reused_part JOIN wanted USING (course_unit_id)
           ORDER BY position, part_id)",
        courseUnitIds
    );
    loadAll(idList(places, "part_id"));

    std::map<std::string, Contents> contents;
    PerOwner<domain::LearningOutcome> learningOutcomes;
    for (const auto& place : places) {
        const std::string owner = text(place, "owner");
        const std::string partId = text(place, "part_id");
        if (place.at("reused").as<bool>()) {
            addReusedPart(contents[owner], partId);
        } else if (learningOutcomes_.contains(partId)) {
            learningOutcomes[owner].push_back(learningOutcomes_.at(partId));
        } else {
            addOwnPart(contents[owner], partId);
        }
    }

    const auto outcomeUnits = database_->execSqlSync(
        R"(SELECT outcome_unit_id, name, credits, course_unit_id
           FROM outcome_unit
           WHERE course_unit_id = ANY(string_to_array($1, ',')::uuid[])
           ORDER BY name)",
        courseUnitIds
    );
    for (const auto& row : outcomeUnits) {
        const std::string outcomeUnitId = text(row, "outcome_unit_id");
        contents[text(row, "course_unit_id")].outcomeUnits.push_back(
            std::make_shared<domain::OutcomeUnit>(
                outcomeUnitId,
                number(row, "credits"),
                text(row, "name"),
                learningOutcomes[outcomeUnitId]
            )
        );
    }
    return contents;
}

void CourseUnitLoader::addOwnPart(
    Contents& contents,
    const std::string& partId
) const {
    if (dimensions_.contains(partId)) {
        contents.dimensions.push_back(dimensions_.at(partId));
    } else if (lessons_.contains(partId)) {
        contents.planning.lessons.push_back(lessons_.at(partId));
    } else {
        contents.planning.assessments.push_back(assessments_.at(partId));
    }
}

void CourseUnitLoader::addReusedPart(
    Contents& contents,
    const std::string& partId
) const {
    if (learningOutcomes_.contains(partId)) {
        contents.reusedLearningOutcomes.push_back(learningOutcomes_.at(partId));
    } else if (dimensions_.contains(partId)) {
        contents.reusedDimensions.push_back(dimensions_.at(partId));
    } else if (lessons_.contains(partId)) {
        contents.planning.reusedLessons.push_back(lessons_.at(partId));
    } else {
        contents.planning.reusedAssessments.push_back(assessments_.at(partId));
    }
}

std::vector<domain::CourseUnitPartPtr> CourseUnitLoader::loadParts(
    const std::vector<std::string>& partIds
) {
    loadAll(asList(partIds));
    std::vector<domain::CourseUnitPartPtr> parts;
    for (const auto& partId : partIds) {
        if (learningOutcomes_.contains(partId)) {
            parts.push_back(learningOutcomes_.at(partId));
        } else if (dimensions_.contains(partId)) {
            parts.push_back(dimensions_.at(partId));
        } else if (lessons_.contains(partId)) {
            parts.push_back(lessons_.at(partId));
        } else {
            parts.push_back(assessments_.at(partId));
        }
    }
    return parts;
}

// The order matters: a criterion points to learning outcomes, and the
// others point to criteria.
void CourseUnitLoader::loadAll(const std::string& partIds) {
    loadLearningOutcomes(partIds);
    loadCriteria(partIds);
    loadDimensions(partIds);
    loadLessons(partIds);
    loadAssessments(partIds);
}

// Also loads the learning outcomes that a criterion of these parts tests.
// The criteria of a reused lesson or dimension test learning outcomes of
// another course unit.
void CourseUnitLoader::loadLearningOutcomes(const std::string& partIds) {
    const auto rows = database_->execSqlSync(
        R"(WITH wanted AS (
               SELECT string_to_array($1, ',')::uuid[] AS ids
           )
           SELECT part_id, shared, number, description
           FROM learning_outcome JOIN part USING (part_id) CROSS JOIN wanted
           WHERE part_id = ANY(ids) OR part_id IN (
               SELECT learning_outcome_id
               FROM criterion_learning_outcome
               JOIN criterion USING (criterion_id)
               LEFT JOIN lesson_criterion USING (criterion_id)
               LEFT JOIN assessment_criterion USING (criterion_id)
               WHERE dimension_id = ANY(ids)
                   OR lesson_id = ANY(ids)
                   OR assessment_id = ANY(ids)
           ))",
        partIds
    );
    for (const auto& row : rows) {
        learningOutcomes_[text(row, "part_id")] =
            std::make_shared<domain::LearningOutcome>(
                partData(row),
                number(row, "number"),
                text(row, "description")
            );
    }
}

void CourseUnitLoader::loadCriteria(const std::string& partIds) {
    const auto rows = database_->execSqlSync(
        R"(WITH wanted AS (
               SELECT string_to_array($1, ',')::uuid[] AS ids
           )
           SELECT DISTINCT
               criterion_id, code, name, weight, minimum_score, explanation
           FROM criterion
           LEFT JOIN lesson_criterion USING (criterion_id)
           LEFT JOIN assessment_criterion USING (criterion_id)
           CROSS JOIN wanted
           WHERE dimension_id = ANY(ids)
               OR lesson_id = ANY(ids)
               OR assessment_id = ANY(ids))",
        partIds
    );
    const std::string criterionIds = idList(rows, "criterion_id");

    PerOwner<domain::Level> levels;
    const auto levelRows = database_->execSqlSync(
        R"(SELECT criterion_id, score, description
           FROM level
           WHERE criterion_id = ANY(string_to_array($1, ',')::uuid[])
           ORDER BY score)",
        criterionIds
    );
    for (const auto& row : levelRows) {
        levels[text(row, "criterion_id")].push_back(
            std::make_shared<domain::Level>(
                number(row, "score"),
                text(row, "description")
            )
        );
    }

    PerOwner<domain::LearningOutcome> tested;
    const auto testedRows = database_->execSqlSync(
        R"(SELECT criterion_id, learning_outcome_id
           FROM criterion_learning_outcome
           WHERE criterion_id = ANY(string_to_array($1, ',')::uuid[]))",
        criterionIds
    );
    for (const auto& row : testedRows) {
        tested[text(row, "criterion_id")].push_back(
            learningOutcomes_.at(text(row, "learning_outcome_id"))
        );
    }

    for (const auto& row : rows) {
        const std::string criterionId = text(row, "criterion_id");
        criteria_[criterionId] =
            std::make_shared<domain::Criterion>(domain::CriterionData{
                .id = criterionId,
                .code = text(row, "code"),
                .name = text(row, "name"),
                .weight = number(row, "weight"),
                .minimumScore = number(row, "minimum_score"),
                .explanation = text(row, "explanation"),
                .levels = levels[criterionId],
                .learningOutcomes = tested[criterionId],
            });
    }
}

void CourseUnitLoader::loadDimensions(const std::string& partIds) {
    PerOwner<domain::Criterion> criteria;
    const auto criterionRows = database_->execSqlSync(
        R"(SELECT dimension_id, criterion_id
           FROM criterion
           WHERE dimension_id = ANY(string_to_array($1, ',')::uuid[])
           ORDER BY code)",
        partIds
    );
    for (const auto& row : criterionRows) {
        criteria[text(row, "dimension_id")].push_back(
            criteria_.at(text(row, "criterion_id"))
        );
    }

    const auto rows = database_->execSqlSync(
        R"(SELECT part_id, shared, name
           FROM dimension JOIN part USING (part_id)
           WHERE part_id = ANY(string_to_array($1, ',')::uuid[]))",
        partIds
    );
    for (const auto& row : rows) {
        const std::string partId = text(row, "part_id");
        dimensions_[partId] = std::make_shared<domain::Dimension>(
            partData(row),
            text(row, "name"),
            criteria[partId]
        );
    }
}

void CourseUnitLoader::loadLessons(const std::string& partIds) {
    PerOwner<domain::Criterion> criteria;
    const auto criterionRows = database_->execSqlSync(
        R"(SELECT lesson_id, criterion_id
           FROM lesson_criterion JOIN criterion USING (criterion_id)
           WHERE lesson_id = ANY(string_to_array($1, ',')::uuid[])
           ORDER BY code)",
        partIds
    );
    for (const auto& row : criterionRows) {
        criteria[text(row, "lesson_id")].push_back(
            criteria_.at(text(row, "criterion_id"))
        );
    }

    const auto rows = database_->execSqlSync(
        R"(SELECT part_id, shared, name, week, description
           FROM lesson JOIN part USING (part_id)
           WHERE part_id = ANY(string_to_array($1, ',')::uuid[]))",
        partIds
    );
    for (const auto& row : rows) {
        const std::string partId = text(row, "part_id");
        lessons_[partId] = std::make_shared<domain::Lesson>(
            partData(row),
            text(row, "name"),
            number(row, "week"),
            text(row, "description"),
            criteria[partId]
        );
    }
}

void CourseUnitLoader::loadAssessments(const std::string& partIds) {
    PerOwner<domain::Criterion> criteria;
    const auto criterionRows = database_->execSqlSync(
        R"(SELECT assessment_id, criterion_id
           FROM assessment_criterion JOIN criterion USING (criterion_id)
           WHERE assessment_id = ANY(string_to_array($1, ',')::uuid[])
           ORDER BY code)",
        partIds
    );
    for (const auto& row : criterionRows) {
        criteria[text(row, "assessment_id")].push_back(
            criteria_.at(text(row, "criterion_id"))
        );
    }

    const auto rows = database_->execSqlSync(
        R"(SELECT part_id, shared, name, kind, start_week, deadline_week
           FROM assessment JOIN part USING (part_id)
           WHERE part_id = ANY(string_to_array($1, ',')::uuid[]))",
        partIds
    );
    for (const auto& row : rows) {
        const std::string partId = text(row, "part_id");
        const auto kind = text(row, "kind") == "TEST"
                              ? domain::AssessmentKind::TEST
                              : domain::AssessmentKind::ASSIGNMENT;
        assessments_[partId] = std::make_shared<domain::Assessment>(
            partData(row),
            text(row, "name"),
            kind,
            number(row, "start_week"),
            number(row, "deadline_week"),
            criteria[partId]
        );
    }
}

} // namespace icde::data
