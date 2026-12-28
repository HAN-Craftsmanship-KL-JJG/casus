// Pattern: Service Layer and GRASP Controller, for UC01 and UC02 (K1).

#ifndef API_APPLICATION_MANAGECOURSEUNITHANDLER_HPP
#define API_APPLICATION_MANAGECOURSEUNITHANDLER_HPP

#include <string>
#include <vector>

#include "CourseUnit.hpp"
#include "CourseUnitPart.hpp"
#include "CourseUnitRepository.hpp"
#include "ProgrammeRepository.hpp"

namespace icde::application {

// Runs the steps of UC01 and UC02 (GRASP Controller, Service Layer).
// It finds and stores the objects, and the domain checks the
// rules (design choice S1).
class ManageCourseUnitHandler {
public:
    explicit ManageCourseUnitHandler(
        domain::ProgrammeRepository& programmes,
        domain::CourseUnitRepository& courseUnits
    );

    [[nodiscard]] std::vector<domain::CourseUnitPtr> listCourseUnits(
        const std::string& programmeName
    ) const;

    [[nodiscard]] domain::CourseUnitPtr getCourseUnit(
        const std::string& courseUnitCode
    ) const;

    void createCourseUnit(
        const std::string& programmeName,
        const std::string& code,
        const std::string& name,
        int credits,
        int numberOfWeeks,
        const std::string& outcomeUnitName,
        int outcomeUnitCredits
    );

    void addOutcomeUnit(
        const std::string& courseUnitCode,
        const std::string& name,
        int credits
    );

    void addLearningOutcome(
        const std::string& courseUnitCode,
        const std::string& outcomeUnitName,
        int number,
        const std::string& description
    );

    void removePart(
        const std::string& courseUnitCode,
        const std::string& partId
    );

    void removeOutcomeUnit(
        const std::string& courseUnitCode,
        const std::string& outcomeUnitName
    );

    void removeCourseUnit(const std::string& courseUnitCode);

    // Changes one field: name, credits or numberOfWeeks.
    // Gives false when another user changed the field first (K8).
    [[nodiscard]] bool changeCourseUnit(
        const std::string& courseUnitCode,
        const std::string& field,
        const std::string& oldValue,
        const std::string& newValue
    );

    // Changes the number or the description of a learning outcome, with
    // the same result as changeCourseUnit.
    [[nodiscard]] bool changeLearningOutcome(
        const std::string& courseUnitCode,
        const std::string& partId,
        const std::string& field,
        const std::string& oldValue,
        const std::string& newValue
    );

private:
    void refuseWhenReused(const domain::CourseUnitPart& part) const;

    domain::ProgrammeRepository* programmes_;
    domain::CourseUnitRepository* courseUnits_;
};

} // namespace icde::application

#endif // API_APPLICATION_MANAGECOURSEUNITHANDLER_HPP
