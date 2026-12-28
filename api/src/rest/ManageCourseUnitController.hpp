// Pattern: Remote Facade, the endpoints of UC01.

#ifndef API_REST_MANAGECOURSEUNITCONTROLLER_HPP
#define API_REST_MANAGECOURSEUNITCONTROLLER_HPP

#include <json/value.h>

#include <string>

#include "ManageCourseUnitHandler.hpp"

namespace icde::rest {

// Translates the REST calls of UC01 to calls of ManageCourseUnitHandler,
// and the result to JSON.
// It has no business rules (Remote Facade).
// A change gives no JSON back.
// The user interface asks for the course unit again, and then also sees
// the changes of others.
class ManageCourseUnitController {
public:
    explicit ManageCourseUnitController(
        application::ManageCourseUnitHandler& handler
    );

    [[nodiscard]] Json::Value listCourseUnits(
        const std::string& programmeName
    ) const;

    [[nodiscard]] Json::Value getCourseUnit(const std::string& code) const;

    void createCourseUnit(const Json::Value& message);

    void addOutcomeUnit(const std::string& code, const Json::Value& message);

    // Throws a ConflictException when another user changed
    // the field first (K8).
    void changeCourseUnit(const std::string& code, const Json::Value& message);

    void removeOutcomeUnit(
        const std::string& code,
        const std::string& outcomeUnitName
    );

    void removeCourseUnit(const std::string& code);

private:
    application::ManageCourseUnitHandler* handler_;
};

} // namespace icde::rest

#endif // API_REST_MANAGECOURSEUNITCONTROLLER_HPP
