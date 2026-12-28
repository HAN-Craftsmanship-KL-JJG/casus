#ifndef API_APPLICATION_MANAGECOURSEUNITHANDLER_HPP
#define API_APPLICATION_MANAGECOURSEUNITHANDLER_HPP

#include <string>

#include "CourseUnitRepository.hpp"
#include "ProgrammeRepository.hpp"

namespace icde::application {

class ManageCourseUnitHandler {
public:
    explicit ManageCourseUnitHandler(
        domain::ProgrammeRepository& programmes,
        domain::CourseUnitRepository& courseUnits
    );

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

private:
    domain::ProgrammeRepository* programmes_;
    domain::CourseUnitRepository* courseUnits_;
};

} // namespace icde::application

#endif // API_APPLICATION_MANAGECOURSEUNITHANDLER_HPP
