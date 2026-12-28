// Pattern: Service Layer and GRASP Controller, for UC08 (K1).

#ifndef API_APPLICATION_VIEWCOVERAGEHANDLER_HPP
#define API_APPLICATION_VIEWCOVERAGEHANDLER_HPP

#include <string>
#include <vector>

#include "Coverage.hpp"
#include "Programme.hpp"
#include "ProgrammeRepository.hpp"

namespace icde::application {

class ViewCoverageHandler {
public:
    explicit ViewCoverageHandler(domain::ProgrammeRepository& programmes);

    // The programmes to choose from in step 1 of UC08.
    [[nodiscard]] std::vector<domain::Programme> getProgrammes() const;

    // Throws when the programme has no learning outcomes (flow 2A).
    [[nodiscard]] std::vector<domain::Coverage> getCoverage(
        const std::string& programmeName
    ) const;

private:
    domain::ProgrammeRepository* programmes_;
};

} // namespace icde::application

#endif // API_APPLICATION_VIEWCOVERAGEHANDLER_HPP
