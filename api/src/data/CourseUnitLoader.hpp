// Pattern: Data Mapper and Identity Map, from rows to course units.

#ifndef API_DATA_COURSEUNITLOADER_HPP
#define API_DATA_COURSEUNITLOADER_HPP

#include <drogon/orm/DbClient.h>
#include <drogon/orm/Result.h>

#include <map>
#include <string>
#include <vector>

#include "Assessment.hpp"
#include "CourseUnit.hpp"
#include "CourseUnitPart.hpp"
#include "Criterion.hpp"
#include "Dimension.hpp"
#include "LearningOutcome.hpp"
#include "Lesson.hpp"

namespace icde::data {

// The query for the rows that loadCourseUnits needs, with the name of the
// programme from its own table (Foreign Key Mapping).
// Each repository adds its own WHERE or ORDER BY.
inline constexpr const char* selectCourseUnits =
    R"(SELECT course_unit.*, programme.name AS programme_name
       FROM course_unit JOIN programme USING (programme_id) )";

// Turns rows into course units with all their parts (Data Mapper).
// A class of its own, so PostgresCourseUnitRepository stays short (Single
// Responsibility Principle).
//
// It loads all rows of one kind with one query, not one query per part.
// So the number of queries stays the same when a course unit grows.
//
// It remembers the objects it made (Identity Map), so a part that two
// course units use is one object.
// Use a new CourseUnitLoader for each question, because an old one
// gives old data (BR6).
class CourseUnitLoader {
public:
    explicit CourseUnitLoader(drogon::orm::DbClient& database);

    // The rows of selectCourseUnits.
    [[nodiscard]] std::vector<domain::CourseUnitPtr> loadCourseUnits(
        const drogon::orm::Result& rows
    );

    [[nodiscard]] std::vector<domain::CourseUnitPartPtr> loadParts(
        const std::vector<std::string>& partIds
    );

private:
    struct Contents;

    drogon::orm::DbClient* database_;
    std::map<std::string, domain::LearningOutcomePtr> learningOutcomes_;
    std::map<std::string, domain::CriterionPtr> criteria_;
    std::map<std::string, domain::DimensionPtr> dimensions_;
    std::map<std::string, domain::LessonPtr> lessons_;
    std::map<std::string, domain::AssessmentPtr> assessments_;

    [[nodiscard]] std::map<std::string, Contents> loadContents(
        const std::string& courseUnitIds
    );

    void addOwnPart(Contents& contents, const std::string& partId) const;
    void addReusedPart(Contents& contents, const std::string& partId) const;
    void loadAll(const std::string& partIds);
    void loadLearningOutcomes(const std::string& partIds);
    void loadCriteria(const std::string& partIds);
    void loadDimensions(const std::string& partIds);
    void loadLessons(const std::string& partIds);
    void loadAssessments(const std::string& partIds);
};

} // namespace icde::data

#endif // API_DATA_COURSEUNITLOADER_HPP
