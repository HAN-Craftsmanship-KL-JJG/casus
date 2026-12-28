#include "ManageCourseUnitHandler.hpp"

#include <string>

#include "CourseUnitRepository.hpp"
#include "ProgrammeRepository.hpp"

namespace icde::application {

ManageCourseUnitHandler::ManageCourseUnitHandler(domain::ProgrammeRepository& programmes,
                                                 domain::CourseUnitRepository& courseUnits)
    : programmes_(&programmes), courseUnits_(&courseUnits) {}

void ManageCourseUnitHandler::createCourseUnit(const std::string& /*programmeName*/,
                                               const std::string& /*code*/,
                                               const std::string& /*name*/, int /*credits*/,
                                               int /*numberOfWeeks*/,
                                               const std::string& /*outcomeUnitName*/,
                                               int /*outcomeUnitCredits*/) {}

void ManageCourseUnitHandler::addOutcomeUnit(const std::string& /*courseUnitCode*/,
                                             const std::string& /*name*/, int /*credits*/) {}

void ManageCourseUnitHandler::addLearningOutcome(const std::string& /*courseUnitCode*/,
                                                 const std::string& /*outcomeUnitName*/,
                                                 int /*number*/,
                                                 const std::string& /*description*/) {}

void ManageCourseUnitHandler::removePart(const std::string& /*courseUnitCode*/,
                                         const std::string& /*partId*/) {}

void ManageCourseUnitHandler::removeOutcomeUnit(const std::string& /*courseUnitCode*/,
                                                const std::string& /*outcomeUnitName*/) {}

void ManageCourseUnitHandler::removeCourseUnit(const std::string& /*courseUnitCode*/) {}

} // namespace icde::application
