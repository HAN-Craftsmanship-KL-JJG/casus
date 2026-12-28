// Pattern: Domain Model, Creator of course units (K7).

#ifndef API_DOMAIN_PROGRAMME_HPP
#define API_DOMAIN_PROGRAMME_HPP

#include <string>
#include <vector>

#include "CourseUnit.hpp"
#include "Coverage.hpp"

namespace icde::domain {

class Programme {
public:
    explicit Programme(std::string name);

    [[nodiscard]] const std::string& name() const;

    [[nodiscard]] CourseUnitPtr createCourseUnit(
        const std::string& code,
        const std::string& name,
        int credits,
        int numberOfWeeks,
        const std::string& outcomeUnitName,
        int outcomeUnitCredits
    );

    [[nodiscard]] std::vector<Coverage> determineCoverage() const;

private:
    std::string name_;
    std::vector<CourseUnitPtr> courseUnits_;
};

} // namespace icde::domain

#endif // API_DOMAIN_PROGRAMME_HPP
