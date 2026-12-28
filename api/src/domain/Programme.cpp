// Pattern: Domain Model, Creator of course units (K7).

#include "Programme.hpp"

#include <algorithm>
#include <memory>
#include <string>
#include <utility>
#include <vector>

#include "CourseUnit.hpp"
#include "Coverage.hpp"
#include "OutcomeUnit.hpp"

namespace icde::domain {

Programme::Programme(std::string name, std::vector<CourseUnitPtr> courseUnits)
    : name_(std::move(name)), courseUnits_(std::move(courseUnits)) {}

const std::string& Programme::name() const {
    return name_;
}

// Programme makes the course unit, because it holds its course units
// (Creator, design choice K7).
// It also asks for the first outcome unit, because a course unit
// has at least one (BR8).
CourseUnitPtr Programme::createCourseUnit(
    const std::string& code,
    const std::string& name,
    int credits,
    int numberOfWeeks,
    const std::string& outcomeUnitName,
    int outcomeUnitCredits
) {
    auto courseUnit = std::make_shared<CourseUnit>(
        CourseUnitData{
            .id = "",
            .code = code,
            .name = name,
            .programmeName = name_,
            .credits = credits,
            .numberOfWeeks = numberOfWeeks,
        },
        std::vector<OutcomeUnitPtr>{
            std::make_shared<OutcomeUnit>(
                "",
                outcomeUnitCredits,
                outcomeUnitName
            ),
        }
    );
    courseUnits_.push_back(courseUnit);
    return courseUnit;
}

// Programme merges, because a reused learning outcome is in more than one
// course unit, and only Programme knows them all (Information Expert).
std::vector<Coverage> Programme::determineCoverage() const {
    std::vector<Coverage> all;
    for (const auto& courseUnit : courseUnits_) {
        for (const auto& coverage : courseUnit->determineCoverage()) {
            const auto existing =
                std::ranges::find_if(all, [&coverage](const Coverage& item) {
                    return item.learningOutcome().isSameAs(
                        coverage.learningOutcome()
                    );
                });
            if (existing == all.end()) {
                all.push_back(coverage);
            } else {
                existing->merge(coverage);
            }
        }
    }
    return all;
}

} // namespace icde::domain
