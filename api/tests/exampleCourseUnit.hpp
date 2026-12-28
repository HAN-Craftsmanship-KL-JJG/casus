// Pattern: none, example data for the tests.

#ifndef API_TESTS_EXAMPLECOURSEUNIT_HPP
#define API_TESTS_EXAMPLECOURSEUNIT_HPP

#include <memory>
#include <string>
#include <vector>

#include "Assessment.hpp"
#include "AssessmentKind.hpp"
#include "CourseUnit.hpp"
#include "Criterion.hpp"
#include "Dimension.hpp"
#include "LearningOutcome.hpp"
#include "Lesson.hpp"
#include "Level.hpp"
#include "OutcomeUnit.hpp"
#include "Planning.hpp"

namespace icde::tests {

// A consistent course unit of 8 weeks: one learning outcome, criterion, lesson
// and assessment, all connected. All its parts are shared. Their ids are the
// code with -LO, -DIM, -LESSON and -ASSESSMENT. Each test starts from this
// course unit and breaks one thing.
inline domain::CourseUnitPtr makeExampleCourseUnit(const std::string& code) {
    constexpr int credits = 15;
    constexpr int numberOfWeeks = 8;
    const auto learningOutcome = std::make_shared<domain::LearningOutcome>(
        domain::PartData{.id = code + "-LO", .shared = true},
        1,
        "Design"
    );
    const auto criterion =
        std::make_shared<domain::Criterion>(domain::CriterionData{
            .id = code + "-CRIT",
            .code = "C1",
            .name = "Diagram",
            .weight = 100,
            .minimumScore = 4,
            .explanation = "The diagram is correct",
            .levels = {std::make_shared<domain::Level>(10, "Fully correct")},
            .learningOutcomes = {learningOutcome},
        });
    const std::vector<domain::CriterionPtr> criteria{criterion};
    const auto dimension = std::make_shared<domain::Dimension>(
        domain::PartData{.id = code + "-DIM", .shared = true},
        "Design",
        criteria
    );
    const auto lesson = std::make_shared<domain::Lesson>(
        domain::PartData{.id = code + "-LESSON", .shared = true},
        "UML",
        2,
        "Classes",
        criteria
    );
    const auto assessment = std::make_shared<domain::Assessment>(
        domain::PartData{.id = code + "-ASSESSMENT", .shared = true},
        "Case",
        domain::AssessmentKind::ASSIGNMENT,
        3,
        5,
        criteria
    );

    return std::make_shared<domain::CourseUnit>(
        domain::CourseUnitData{
            .id = code + "-ID",
            .code = code,
            .name = "Example",
            .programmeName = "HBO-ICT",
            .credits = credits,
            .numberOfWeeks = numberOfWeeks,
        },
        std::vector<domain::OutcomeUnitPtr>{
            std::make_shared<domain::OutcomeUnit>(
                code + "-UNIT",
                credits,
                "Software Design",
                std::vector<domain::LearningOutcomePtr>{
                    learningOutcome,
                }
            ),
        },
        domain::CourseUnitParts{
            .dimensions = {dimension},
            .reusedDimensions = {},
            .planning =
                {
                    .lessons = {lesson},
                    .assessments = {assessment},
                    .reusedLessons = {},
                    .reusedAssessments = {},
                },
            .reusedLearningOutcomes = {},
        }
    );
}

// A course unit with one outcome unit and nothing else.
inline domain::CourseUnitPtr makeEmptyCourseUnit(
    const std::string& code,
    int numberOfWeeks = 4
) {
    return std::make_shared<domain::CourseUnit>(
        domain::CourseUnitData{
            .id = code + "-ID",
            .code = code,
            .name = "Empty",
            .programmeName = "HBO-ICT",
            .credits = 4,
            .numberOfWeeks = numberOfWeeks,
        },
        std::vector<domain::OutcomeUnitPtr>{
            std::make_shared<domain::OutcomeUnit>("", 4, "Basics"),
        }
    );
}

} // namespace icde::tests

#endif // API_TESTS_EXAMPLECOURSEUNIT_HPP
