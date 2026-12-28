#include "Programme.hpp"

#include <memory>
#include <string>
#include <utility>
#include <vector>

#include "CourseUnit.hpp"
#include "Coverage.hpp"

namespace icde::domain {

Programme::Programme(std::string name) : name_(std::move(name)) {}

const std::string& Programme::name() const {
    return name_;
}

// Unfinished instance operation from the class diagram.
// NOLINTNEXTLINE(readability-convert-member-functions-to-static)
std::shared_ptr<CourseUnit> Programme::createCourseUnit(const std::string& /*code*/,
                                                        const std::string& /*name*/,
                                                        int /*credits*/, int /*numberOfWeeks*/,
                                                        const std::string& /*outcomeUnitName*/,
                                                        int /*outcomeUnitCredits*/) {
    return {};
}

// Unfinished instance operation from the class diagram.
// NOLINTNEXTLINE(readability-convert-member-functions-to-static)
std::vector<Coverage> Programme::determineCoverage() const {
    return {};
}

} // namespace icde::domain
