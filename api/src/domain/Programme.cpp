// Pattern: Domain Model, Creator of course units (K7).

#include "Programme.hpp"

#include <memory>
#include <string>
#include <utility>
#include <vector>

#include "CourseUnit.hpp"
#include "Coverage.hpp"
#include "OutcomeUnit.hpp"
#include "Planning.hpp"
#include "Rubric.hpp"

namespace icde::domain {

Programme::Programme(std::string name) : name_(std::move(name)) {}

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
        },
        std::vector<OutcomeUnitPtr>{
            std::make_shared<OutcomeUnit>(
                "",
                outcomeUnitCredits,
                outcomeUnitName
            ),
        },
        std::make_shared<Rubric>(),
        std::make_shared<Planning>(numberOfWeeks)
    );
    courseUnits_.push_back(courseUnit);
    return courseUnit;
}

// Unfinished instance operation from the class diagram.
// NOLINTNEXTLINE(readability-convert-member-functions-to-static)
std::vector<Coverage> Programme::determineCoverage() const {
    return {};
}

} // namespace icde::domain
