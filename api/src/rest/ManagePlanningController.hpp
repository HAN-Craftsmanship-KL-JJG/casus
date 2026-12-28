// Pattern: Remote Facade, the endpoints of UC04 and UC11.

#ifndef API_REST_MANAGEPLANNINGCONTROLLER_HPP
#define API_REST_MANAGEPLANNINGCONTROLLER_HPP

#include <json/value.h>

#include <string>

#include "ManagePlanningHandler.hpp"

namespace icde::rest {

// Translates the REST calls of UC04 and UC11 to calls of
// ManagePlanningHandler, and the result to JSON.
// It has no business rules (Remote Facade).
// Saving gives the violations of the saved part, so the user sees the warning
// at once (flow 6A).
class ManagePlanningController {
public:
    explicit ManagePlanningController(
        application::ManagePlanningHandler& handler
    );

    [[nodiscard]] Json::Value getCriteria(
        const std::string& courseUnitCode
    ) const;

    [[nodiscard]] Json::Value addLesson(
        const std::string& courseUnitCode,
        const Json::Value& message
    );

    // Throws a ConflictException when another user changed
    // the field first (K8).
    [[nodiscard]] Json::Value changeLesson(
        const std::string& courseUnitCode,
        const std::string& partId,
        const Json::Value& message
    );

    [[nodiscard]] Json::Value addAssessment(
        const std::string& courseUnitCode,
        const Json::Value& message
    );

    // Throws a ConflictException, as changeLesson does.
    [[nodiscard]] Json::Value changeAssessment(
        const std::string& courseUnitCode,
        const std::string& partId,
        const Json::Value& message
    );

    [[nodiscard]] Json::Value addLessonCriterion(
        const std::string& courseUnitCode,
        const std::string& partId,
        const std::string& criterionCode
    );

    [[nodiscard]] Json::Value removeLessonCriterion(
        const std::string& courseUnitCode,
        const std::string& partId,
        const std::string& criterionCode
    );

    [[nodiscard]] Json::Value addAssessmentCriterion(
        const std::string& courseUnitCode,
        const std::string& partId,
        const std::string& criterionCode
    );

    [[nodiscard]] Json::Value removeAssessmentCriterion(
        const std::string& courseUnitCode,
        const std::string& partId,
        const std::string& criterionCode
    );

private:
    application::ManagePlanningHandler* handler_;
};

} // namespace icde::rest

#endif // API_REST_MANAGEPLANNINGCONTROLLER_HPP
