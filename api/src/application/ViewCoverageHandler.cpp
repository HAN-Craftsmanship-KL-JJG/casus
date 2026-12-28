// Pattern: Service Layer and GRASP Controller, for UC08 (K1).

#include "ViewCoverageHandler.hpp"

#include <string>
#include <vector>

#include "Coverage.hpp"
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
    [[maybe_unused]] const auto found = programmes_->find(programmeName);
    return {};
}

} // namespace icde::application
