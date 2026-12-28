// Pattern: Service Layer and GRASP Controller, for UC03 (K1).

#ifndef API_APPLICATION_MANAGERUBRICHANDLER_HPP
#define API_APPLICATION_MANAGERUBRICHANDLER_HPP

#include <map>
#include <string>
#include <vector>

#include "CourseUnitRepository.hpp"

namespace icde::application {

class ManageRubricHandler {
public:
    explicit ManageRubricHandler(domain::CourseUnitRepository& courseUnits);

    void addDimension(
        const std::string& courseUnitCode,
        const std::string& name,
        const std::string& criterionCode,
        const std::string& criterionName,
        int weight,
        int minimumScore,
        const std::string& explanation,
        const std::map<int, std::string>& levels,
        const std::vector<int>& learningOutcomeNumbers
    );

    void addCriterion(
        const std::string& courseUnitCode,
        const std::string& dimensionName,
        const std::string& code,
        const std::string& name,
        int weight,
        int minimumScore,
        const std::string& explanation,
        const std::map<int, std::string>& levels,
        const std::vector<int>& learningOutcomeNumbers
    );

    void removeCriterion(
        const std::string& courseUnitCode,
        const std::string& dimensionName,
        const std::string& code
    );

    // Changes the name, weight, minimumScore or explanation.
    // Gives false when another user changed the field first (K8).
    [[nodiscard]] bool changeCriterion(
        const std::string& courseUnitCode,
        const std::string& dimensionName,
        const std::string& code,
        const std::string& field,
        const std::string& oldValue,
        const std::string& newValue
    );

private:
    domain::CourseUnitRepository* courseUnits_;
};

} // namespace icde::application

#endif // API_APPLICATION_MANAGERUBRICHANDLER_HPP
