// Pattern: Repository and Data Mapper, for course units.
// Pattern: Optimistic Offline Lock in changeField (K8).

#include "PostgresCourseUnitRepository.hpp"

#include <drogon/orm/DbClient.h>

#include <map>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

#include "Assessment.hpp"
#include "AssessmentKind.hpp"
#include "CourseUnit.hpp"
#include "CourseUnitLoader.hpp"
#include "CourseUnitPart.hpp"
#include "Criterion.hpp"
#include "Dimension.hpp"
#include "LearningOutcome.hpp"
#include "Lesson.hpp"
#include "OutcomeUnit.hpp"
#include "Planning.hpp"
#include "Rubric.hpp"
#include "joinTexts.hpp"
#include "transaction.hpp"

namespace icde::data {

namespace {

// The fields that changeField can change, each with its own UPDATE.
// SQL has no parameter for the name of a table or column.
// The field comes from the user, so it must never become a part of the
// SQL (SQL injection).
// It only selects one of these statements.
// Each statement compares the old value and writes the new
// one in one step (K8).
// PostgreSQL then lets only the first of two users change the field
// (Optimistic Offline Lock).
const std::map<std::string, std::string>& updates() {
    static const std::map<std::string, std::string> all{
        {
            "CourseUnit.name",
            "UPDATE course_unit SET name = $3 "
            "WHERE course_unit_id::text = $1 AND name IS NOT DISTINCT FROM $2",
        },
        {
            "CourseUnit.credits",
            "UPDATE course_unit SET credits = $3::text::integer "
            "WHERE course_unit_id::text = $1 AND credits::text IS NOT DISTINCT "
            "FROM $2",
        },
        {
            "CourseUnit.numberOfWeeks",
            "UPDATE course_unit SET number_of_weeks = $3::text::integer "
            "WHERE course_unit_id::text = $1 AND number_of_weeks::text IS NOT "
            "DISTINCT FROM $2",
        },
        {
            "LearningOutcome.number",
            "UPDATE learning_outcome SET number = $3::text::integer "
            "WHERE part_id::text = $1 "
            "AND number::text IS NOT DISTINCT FROM $2",
        },
        {
            "LearningOutcome.description",
            "UPDATE learning_outcome SET description = $3 "
            "WHERE part_id::text = $1 "
            "AND description IS NOT DISTINCT FROM $2",
        },
        {
            "Lesson.name",
            "UPDATE lesson SET name = $3 "
            "WHERE part_id::text = $1 AND name IS NOT DISTINCT FROM $2",
        },
        {
            "Lesson.week",
            "UPDATE lesson SET week = $3::text::integer "
            "WHERE part_id::text = $1 AND week::text IS NOT DISTINCT FROM $2",
        },
        // The user sees a description without value as an empty text.
        {
            "Lesson.description",
            "UPDATE lesson SET description = $3 "
            "WHERE part_id::text = $1 "
            "AND COALESCE(description, '') = $2",
        },
        {
            "Assessment.name",
            "UPDATE assessment SET name = $3 "
            "WHERE part_id::text = $1 AND name IS NOT DISTINCT FROM $2",
        },
        // The statement also compares the two weeks (BR14).
        // One user can move the start week while another moves the deadline
        // week. Each change is right on its own, but not together.
        {
            "Assessment.startWeek",
            "UPDATE assessment SET start_week = $3::text::integer "
            "WHERE part_id::text = $1 "
            "AND start_week::text IS NOT DISTINCT FROM $2 "
            "AND $3::text::integer <= deadline_week",
        },
        {
            "Assessment.deadlineWeek",
            "UPDATE assessment SET deadline_week = $3::text::integer "
            "WHERE part_id::text = $1 "
            "AND deadline_week::text IS NOT DISTINCT FROM $2 "
            "AND start_week <= $3::text::integer",
        },
        {
            "Criterion.name",
            "UPDATE criterion SET name = $3 "
            "WHERE criterion_id::text = $1 AND name IS NOT DISTINCT FROM $2",
        },
        // numeric(8, 2) as text is 40.00, and the user saw 40.
        {
            "Criterion.weight",
            "UPDATE criterion SET weight = $3::text::integer "
            "WHERE criterion_id::text = $1 "
            "AND weight::integer::text IS NOT DISTINCT FROM $2",
        },
        {
            "Criterion.minimumScore",
            "UPDATE criterion SET minimum_score = $3::text::integer "
            "WHERE criterion_id::text = $1 "
            "AND minimum_score::integer::text IS NOT DISTINCT FROM $2",
        },
        // The user sees an explanation without value as an empty text.
        {
            "Criterion.explanation",
            "UPDATE criterion SET explanation = $3 "
            "WHERE criterion_id::text = $1 "
            "AND COALESCE(explanation, '') = $2",
        },
        {
            "CourseUnitPart.shared",
            "UPDATE part SET shared = $3::text::boolean "
            "WHERE part_id::text = $1 "
            "AND shared::text IS NOT DISTINCT FROM $2",
        },
    };
    return all;
}

std::string storeCourseUnitRow(
    drogon::orm::DbClient& database,
    const domain::CourseUnit& courseUnit
) {
    if (!courseUnit.id().empty()) {
        return courseUnit.id();
    }
    const auto rows = database.execSqlSync(
        R"(INSERT INTO course_unit
               (code, name, credits, number_of_weeks, programme_id)
           SELECT $1::text, $2::text, $3::integer, $4::integer, programme_id
           FROM programme WHERE name = $5 LIMIT 1
           RETURNING course_unit_id)",
        courseUnit.code(),
        courseUnit.name(),
        courseUnit.credits(),
        courseUnit.planning().numberOfWeeks(),
        courseUnit.programmeName()
    );
    return rows.at(0).at("course_unit_id").as<std::string>();
}

// Gives the id, because a new learning outcome needs the id of its outcome
// unit (Foreign Key Mapping).
std::string storeOutcomeUnitRow(
    drogon::orm::DbClient& database,
    const std::string& courseUnitId,
    const domain::OutcomeUnit& outcomeUnit
) {
    if (!outcomeUnit.id().empty()) {
        return outcomeUnit.id();
    }
    const auto rows = database.execSqlSync(
        "INSERT INTO outcome_unit (name, credits, course_unit_id) "
        "VALUES ($1, $2, $3) RETURNING outcome_unit_id",
        outcomeUnit.name(),
        outcomeUnit.credits(),
        courseUnitId
    );
    return rows.at(0).at("outcome_unit_id").as<std::string>();
}

// One statement for both tables of a part (Class Table Inheritance).
// The WITH part makes the row in part, and its new id goes into
// the row of the kind.
void storeLearningOutcome(
    drogon::orm::DbClient& database,
    const std::string& outcomeUnitId,
    const domain::LearningOutcome& learningOutcome
) {
    database.execSqlSync(
        R"(WITH added AS (INSERT INTO part DEFAULT VALUES RETURNING part_id)
           INSERT INTO learning_outcome
               (part_id, number, description, outcome_unit_id)
           SELECT part_id, $1::integer, $2::text, $3::text::uuid
           FROM added)",
        learningOutcome.number(),
        learningOutcome.description(),
        outcomeUnitId
    );
}

// The criterion with its levels, and a row for each learning outcome
// that it tests (Association Table Mapping).
void storeCriterion(
    drogon::orm::DbClient& database,
    const std::string& dimensionId,
    const domain::Criterion& criterion
) {
    const auto rows = database.execSqlSync(
        R"(INSERT INTO criterion
               (code, name, weight, minimum_score, explanation, dimension_id)
           VALUES ($1, $2, $3::integer, $4::integer, $5, $6)
           RETURNING criterion_id)",
        criterion.code(),
        criterion.name(),
        criterion.weight(),
        criterion.minimumScore(),
        criterion.explanation(),
        dimensionId
    );
    const auto criterionId = rows.at(0).at("criterion_id").as<std::string>();
    for (const auto& level : criterion.levels()) {
        database.execSqlSync(
            "INSERT INTO level (score, description, criterion_id) "
            "VALUES ($1::integer, $2, $3)",
            level->score(),
            level->description(),
            criterionId
        );
    }
    for (const auto& learningOutcome : criterion.learningOutcomes()) {
        database.execSqlSync(
            "INSERT INTO criterion_learning_outcome "
            "(criterion_id, learning_outcome_id) VALUES ($1, $2)",
            criterionId,
            learningOutcome->id()
        );
    }
}

// Two tables in one statement, as in storeLearningOutcome.
// Gives the id, because a new criterion needs the id of its dimension
// (Foreign Key Mapping).
std::string storeDimensionRow(
    drogon::orm::DbClient& database,
    const std::string& courseUnitId,
    const domain::Dimension& dimension
) {
    if (!dimension.id().empty()) {
        return dimension.id();
    }
    const auto rows = database.execSqlSync(
        R"(WITH added AS (INSERT INTO part DEFAULT VALUES RETURNING part_id)
           INSERT INTO dimension (part_id, name, course_unit_id)
           SELECT part_id, $1::text, $2::text::uuid
           FROM added
           RETURNING part_id)",
        dimension.name(),
        courseUnitId
    );
    return rows.at(0).at("part_id").as<std::string>();
}

// The new outcome units and learning outcomes of the course unit.
void storeOutcomeUnits(
    drogon::orm::DbClient& database,
    const std::string& courseUnitId,
    const domain::CourseUnit& courseUnit
) {
    for (const auto& outcomeUnit : courseUnit.outcomeUnits()) {
        const std::string outcomeUnitId =
            storeOutcomeUnitRow(database, courseUnitId, *outcomeUnit);
        for (const auto& learningOutcome : outcomeUnit->learningOutcomes()) {
            if (learningOutcome->id().empty()) {
                storeLearningOutcome(database, outcomeUnitId, *learningOutcome);
            }
        }
    }
}

// The new dimensions, and the new criteria of every own dimension.
void storeRubric(
    drogon::orm::DbClient& database,
    const std::string& courseUnitId,
    const domain::Rubric& rubric
) {
    for (const auto& dimension : rubric.ownDimensions()) {
        const std::string dimensionId =
            storeDimensionRow(database, courseUnitId, *dimension);
        for (const auto& criterion : dimension->criteria()) {
            if (criterion->id().empty()) {
                storeCriterion(database, dimensionId, *criterion);
            }
        }
    }
}

// Two tables in one statement, as in storeLearningOutcome.
void storeLesson(
    drogon::orm::DbClient& database,
    const std::string& courseUnitId,
    const domain::Lesson& lesson
) {
    const auto rows = database.execSqlSync(
        R"(WITH added AS (INSERT INTO part DEFAULT VALUES RETURNING part_id)
           INSERT INTO lesson (part_id, name, week, description, course_unit_id)
           SELECT part_id, $1::text, $2::integer, $3::text, $4::text::uuid
           FROM added
           RETURNING part_id)",
        lesson.name(),
        lesson.week(),
        lesson.description(),
        courseUnitId
    );
    const auto lessonId = rows.at(0).at("part_id").as<std::string>();
    for (const domain::CriterionPtr& criterion : lesson.criteria()) {
        database.execSqlSync(
            "INSERT INTO lesson_criterion (lesson_id, criterion_id) VALUES "
            "($1, $2)",
            lessonId,
            criterion->id()
        );
    }
}

void storeAssessment(
    drogon::orm::DbClient& database,
    const std::string& courseUnitId,
    const domain::Assessment& assessment
) {
    const std::string kind =
        assessment.assessmentKind() == domain::AssessmentKind::TEST
            ? "TEST"
            : "ASSIGNMENT";
    const auto rows = database.execSqlSync(
        R"(WITH added AS (INSERT INTO part DEFAULT VALUES RETURNING part_id)
           INSERT INTO assessment
               (part_id, name, kind, start_week, deadline_week, course_unit_id)
           SELECT
               part_id, $1::text, $2::text, $3::integer, $4::integer,
               $5::text::uuid
           FROM added
           RETURNING part_id)",
        assessment.name(),
        kind,
        assessment.startWeek(),
        assessment.deadlineWeek(),
        courseUnitId
    );
    const auto assessmentId = rows.at(0).at("part_id").as<std::string>();
    for (const auto& criterion : assessment.criteria()) {
        database.execSqlSync(
            "INSERT INTO assessment_criterion (assessment_id, criterion_id) "
            "VALUES ($1, $2)",
            assessmentId,
            criterion->id()
        );
    }
}

// Deletes parts of any kind. The ids are one text, with commas between them.
// Only a dimension has rows that do not go with it: its criteria and
// their levels.
// So those go first.
void deleteParts(drogon::orm::DbClient& database, const std::string& partIds) {
    database.execSqlSync(
        R"(DELETE FROM level WHERE criterion_id IN (
               SELECT criterion_id FROM criterion
               WHERE dimension_id = ANY(string_to_array($1, ',')::uuid[])))",
        partIds
    );
    database.execSqlSync(
        "DELETE FROM criterion "
        "WHERE dimension_id = ANY(string_to_array($1, ',')::uuid[])",
        partIds
    );
    database.execSqlSync(
        "DELETE FROM part WHERE part_id = ANY(string_to_array($1, "
        "',')::uuid[])",
        partIds
    );
}

} // namespace

PostgresCourseUnitRepository::PostgresCourseUnitRepository(
    drogon::orm::DbClientPtr database
)
    : database_(std::move(database)) {}

domain::CourseUnitPtr PostgresCourseUnitRepository::find(
    const std::string& code
) const {
    std::vector<domain::CourseUnitPtr> courseUnits;
    inTransaction(
        *database_,
        [&courseUnits, &code](drogon::orm::DbClient& transaction) {
            courseUnits = CourseUnitLoader{transaction}.loadCourseUnits(
                transaction.execSqlSync(
                    std::string{selectCourseUnits} + "WHERE code = $1",
                    code
                )
            );
        }
    );
    return courseUnits.empty() ? nullptr : courseUnits.front();
}

std::vector<domain::CourseUnitPtr>
PostgresCourseUnitRepository::findAll() const {
    std::vector<domain::CourseUnitPtr> courseUnits;
    inTransaction(
        *database_,
        [&courseUnits](drogon::orm::DbClient& transaction) {
            courseUnits = CourseUnitLoader{transaction}.loadCourseUnits(
                transaction.execSqlSync(
                    std::string{selectCourseUnits} + "ORDER BY code"
                )
            );
        }
    );
    return courseUnits;
}

std::vector<domain::CourseUnitPartPtr>
PostgresCourseUnitRepository::findSharedParts() const {
    std::vector<domain::CourseUnitPartPtr> parts;
    inTransaction(*database_, [&parts](drogon::orm::DbClient& transaction) {
        std::vector<std::string> partIds;
        for (const auto& row : transaction.execSqlSync(
                 "SELECT part_id FROM part WHERE shared ORDER BY part_id"
             )) {
            partIds.push_back(row.at("part_id").as<std::string>());
        }
        parts = CourseUnitLoader{transaction}.loadParts(partIds);
    });
    return parts;
}

domain::CourseUnitPartPtr PostgresCourseUnitRepository::findSharedPart(
    const std::string& partId
) const {
    domain::CourseUnitPartPtr part;
    inTransaction(
        *database_,
        [&part, &partId](drogon::orm::DbClient& transaction) {
            // Compares as text, because PostgreSQL gives an error for a
            // uuid that is not valid.
            // For the user such an id is a part that does not exist.
            const auto rows = transaction.execSqlSync(
                "SELECT part_id FROM part WHERE shared AND part_id::text = "
                "lower($1)",
                partId
            );
            if (!rows.empty()) {
                part =
                    CourseUnitLoader{transaction}
                        .loadParts({rows.at(0).at("part_id").as<std::string>()})
                        .front();
            }
        }
    );
    return part;
}

bool PostgresCourseUnitRepository::isReused(const std::string& partId) const {
    const auto rows = database_->execSqlSync(
        "SELECT 1 FROM reused_part WHERE part_id::text = $1 LIMIT 1",
        partId
    );
    return !rows.empty();
}

// An empty id means new, see PartData. CourseUnitRepository tells why
// the rest is skipped.
void PostgresCourseUnitRepository::save(const domain::CourseUnit& courseUnit) {
    inTransaction(
        *database_,
        [&courseUnit](drogon::orm::DbClient& transaction) {
            const std::string courseUnitId =
                storeCourseUnitRow(transaction, courseUnit);
            storeOutcomeUnits(transaction, courseUnitId, courseUnit);
            storeRubric(transaction, courseUnitId, courseUnit.rubric());
            for (const auto& lesson : courseUnit.planning().ownLessons()) {
                if (lesson->id().empty()) {
                    storeLesson(transaction, courseUnitId, *lesson);
                }
            }
            for (const auto& assessment :
                 courseUnit.planning().ownAssessments()) {
                if (assessment->id().empty()) {
                    storeAssessment(transaction, courseUnitId, *assessment);
                }
            }
            for (const auto& part : courseUnit.listReusedParts()) {
                transaction.execSqlSync(
                    "INSERT INTO reused_part (course_unit_id, part_id) "
                    "VALUES ($1, $2) ON CONFLICT DO NOTHING",
                    courseUnitId,
                    part->id()
                );
            }
        }
    );
}

// CourseUnitRepository gives these parameters.
bool PostgresCourseUnitRepository::changeField(
    // NOLINTNEXTLINE(bugprone-easily-swappable-parameters)
    const std::string& objectId,
    const std::string& field,
    const std::string& oldValue,
    const std::string& newValue
) {
    const auto update = updates().find(field);
    if (update == updates().end()) {
        // A mistake in our own code, not of the user, so no
        // InvalidInputException.
        throw std::logic_error{"changeField does not know the field " + field};
    }
    const auto result =
        database_->execSqlSync(update->second, objectId, oldValue, newValue);
    return result.affectedRows() == 1;
}

// ON CONFLICT and DELETE accept a link that another user already added or
// deleted, so two users never get a conflict (K12).
void PostgresCourseUnitRepository::linkCriterion(
    const domain::Lesson& lesson,
    const domain::Criterion& criterion
) {
    database_->execSqlSync(
        "INSERT INTO lesson_criterion (lesson_id, criterion_id) "
        "VALUES ($1, $2) ON CONFLICT DO NOTHING",
        lesson.id(),
        criterion.id()
    );
}

void PostgresCourseUnitRepository::unlinkCriterion(
    const domain::Lesson& lesson,
    const domain::Criterion& criterion
) {
    database_->execSqlSync(
        "DELETE FROM lesson_criterion "
        "WHERE lesson_id = $1 AND criterion_id = $2",
        lesson.id(),
        criterion.id()
    );
}

void PostgresCourseUnitRepository::linkCriterion(
    const domain::Assessment& assessment,
    const domain::Criterion& criterion
) {
    database_->execSqlSync(
        "INSERT INTO assessment_criterion (assessment_id, criterion_id) "
        "VALUES ($1, $2) ON CONFLICT DO NOTHING",
        assessment.id(),
        criterion.id()
    );
}

void PostgresCourseUnitRepository::unlinkCriterion(
    const domain::Assessment& assessment,
    const domain::Criterion& criterion
) {
    database_->execSqlSync(
        "DELETE FROM assessment_criterion "
        "WHERE assessment_id = $1 AND criterion_id = $2",
        assessment.id(),
        criterion.id()
    );
}

void PostgresCourseUnitRepository::remove(
    const domain::CourseUnit& courseUnit
) {
    inTransaction(
        *database_,
        [&courseUnit](drogon::orm::DbClient& transaction) {
            // First the parts and the outcome units: the database refuses to
            // delete a course unit that still has them.
            std::vector<std::string> partIds;
            for (const auto& part : courseUnit.listOwnParts()) {
                partIds.push_back(part->id());
            }
            deleteParts(transaction, domain::joinTexts(partIds, ","));
            transaction.execSqlSync(
                "DELETE FROM outcome_unit WHERE course_unit_id = $1",
                courseUnit.id()
            );
            transaction.execSqlSync(
                "DELETE FROM course_unit WHERE course_unit_id = $1",
                courseUnit.id()
            );
        }
    );
}

// The table part has a row for each kind of part, and the row of the kind
// goes with it (Class Table Inheritance).
void PostgresCourseUnitRepository::removePart(
    const domain::CourseUnitPart& part
) {
    inTransaction(*database_, [&part](drogon::orm::DbClient& transaction) {
        deleteParts(transaction, part.id());
    });
}

// Only the links of own parts go: other course units keep theirs.
// A learning outcome has links from criteria, and a dimension from lessons and
// assessments. Each statement does nothing for another kind of part, so there
// is no if per kind here.
void PostgresCourseUnitRepository::removeReusedPart(
    const domain::CourseUnit& courseUnit,
    const domain::CourseUnitPart& part
) {
    inTransaction(
        *database_,
        [&courseUnit, &part](drogon::orm::DbClient& transaction) {
            transaction.execSqlSync(
                R"(DELETE FROM criterion_learning_outcome
                   WHERE learning_outcome_id = $2 AND criterion_id IN (
                       SELECT criterion_id
                       FROM criterion
                       JOIN dimension ON dimension_id = part_id
                       WHERE course_unit_id = $1))",
                courseUnit.id(),
                part.id()
            );
            transaction.execSqlSync(
                R"(DELETE FROM lesson_criterion
                   WHERE criterion_id IN (
                       SELECT criterion_id FROM criterion
                       WHERE dimension_id = $2)
                   AND lesson_id IN (
                       SELECT part_id FROM lesson WHERE course_unit_id = $1))",
                courseUnit.id(),
                part.id()
            );
            transaction.execSqlSync(
                R"(DELETE FROM assessment_criterion
                   WHERE criterion_id IN (
                       SELECT criterion_id FROM criterion
                       WHERE dimension_id = $2)
                   AND assessment_id IN (
                       SELECT part_id FROM assessment
                       WHERE course_unit_id = $1))",
                courseUnit.id(),
                part.id()
            );
            transaction.execSqlSync(
                "DELETE FROM reused_part "
                "WHERE course_unit_id = $1 AND part_id = $2",
                courseUnit.id(),
                part.id()
            );
        }
    );
}

// The levels first, because the database does not delete them with the
// criterion. It does delete the links to lessons, assessments and
// learning outcomes.
void PostgresCourseUnitRepository::removeCriterion(
    const domain::Criterion& criterion
) {
    inTransaction(*database_, [&criterion](drogon::orm::DbClient& transaction) {
        transaction.execSqlSync(
            "DELETE FROM level WHERE criterion_id = $1",
            criterion.id()
        );
        transaction.execSqlSync(
            "DELETE FROM criterion WHERE criterion_id = $1",
            criterion.id()
        );
    });
}

void PostgresCourseUnitRepository::removeOutcomeUnit(
    const domain::OutcomeUnit& outcomeUnit
) {
    database_->execSqlSync(
        "DELETE FROM outcome_unit WHERE outcome_unit_id = $1",
        outcomeUnit.id()
    );
}

} // namespace icde::data
