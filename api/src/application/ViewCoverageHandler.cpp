// Pattern: Service Layer and GRASP Controller, for UC08 (K1).

#include "ViewCoverageHandler.hpp"

#include <string>
#include <vector>

#include "Coverage.hpp"
#include "InvalidInputException.hpp"
#include "NotFoundException.hpp"
#include "Programme.hpp"
#include "ProgrammeRepository.hpp"

namespace icde::application {

ViewCoverageHandler::ViewCoverageHandler(
    domain::ProgrammeRepository& programmes
)
    : programmes_(&programmes) {}

std::vector<domain::Programme> ViewCoverageHandler::getProgrammes() const {
    return programmes_->findAll();
}

std::vector<domain::Coverage> ViewCoverageHandler::getCoverage(
    const std::string& programmeName
) const {
    const auto programme = programmes_->find(programmeName);
    if (!programme) {
        throw domain::NotFoundException{
            "The programme " + programmeName + " does not exist."
        };
    }
    auto coverage = programme->determineCoverage();
    if (coverage.empty()) {
        throw domain::InvalidInputException{
            "The programme " + programmeName + " has no learning outcomes yet."
        };
    }
    return coverage;
}

} // namespace icde::application
