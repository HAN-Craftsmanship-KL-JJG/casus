#include "ManageRubricHandler.hpp"

#include <map>
#include <string>
#include <vector>

#include "CourseUnitRepository.hpp"

namespace icde::application {

ManageRubricHandler::ManageRubricHandler(domain::CourseUnitRepository& courseUnits)
    : courseUnits_(&courseUnits) {}

void ManageRubricHandler::addDimension(const std::string& /*courseUnitCode*/,
                                       const std::string& /*name*/,
                                       const std::string& /*criterionCode*/,
                                       const std::string& /*criterionName*/, int /*weight*/,
                                       int /*minimumScore*/, const std::string& /*explanation*/,
                                       const std::map<int, std::string>& /*levels*/,
                                       const std::vector<int>& /*learningOutcomeNumbers*/) {}

void ManageRubricHandler::addCriterion(const std::string& /*courseUnitCode*/,
                                       const std::string& /*dimensionName*/,
                                       const std::string& /*code*/, const std::string& /*name*/,
                                       int /*weight*/, int /*minimumScore*/,
                                       const std::string& /*explanation*/,
                                       const std::map<int, std::string>& /*levels*/,
                                       const std::vector<int>& /*learningOutcomeNumbers*/) {}

void ManageRubricHandler::removeCriterion(const std::string& /*courseUnitCode*/,
                                          const std::string& /*dimensionName*/,
                                          const std::string& /*code*/) {}

} // namespace icde::application
