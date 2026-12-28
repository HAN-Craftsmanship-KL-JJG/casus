// Pattern: Remote Facade, the endpoints of UC03.

#ifndef API_REST_MANAGERUBRICCONTROLLER_HPP
#define API_REST_MANAGERUBRICCONTROLLER_HPP

#include <json/value.h>

#include <string>

#include "ManageRubricHandler.hpp"

namespace icde::rest {

// Translates the REST calls of UC03 to calls of ManageRubricHandler.
// It has no business rules (Remote Facade).
// It gives no JSON back, as ManageCourseUnitController explains.
class ManageRubricController {
public:
    explicit ManageRubricController(application::ManageRubricHandler& handler);

    void addDimension(
        const std::string& courseUnitCode,
        const Json::Value& message
    );

    void addCriterion(
        const std::string& courseUnitCode,
        const std::string& dimensionName,
        const Json::Value& message
    );

    // Throws a ConflictException when another user changed
    // the field first (K8).
    void changeCriterion(
        const std::string& courseUnitCode,
        const std::string& dimensionName,
        const std::string& criterionCode,
        const Json::Value& message
    );

    void removeCriterion(
        const std::string& courseUnitCode,
        const std::string& dimensionName,
        const std::string& criterionCode
    );

private:
    application::ManageRubricHandler* handler_;
};

} // namespace icde::rest

#endif // API_REST_MANAGERUBRICCONTROLLER_HPP
