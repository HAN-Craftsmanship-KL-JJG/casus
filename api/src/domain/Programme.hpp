#ifndef API_DOMAIN_PROGRAMME_HPP
#define API_DOMAIN_PROGRAMME_HPP

#include <memory>
#include <string>
#include <vector>

#include "Coverage.hpp"

namespace icde::domain {

class CourseUnit;

class Programme {
public:
    explicit Programme(std::string name);

    [[nodiscard]] const std::string& name() const;

    [[nodiscard]] std::shared_ptr<CourseUnit> createCourseUnit(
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
    std::vector<std::shared_ptr<CourseUnit>> courseUnits_;
};

} // namespace icde::domain

#endif // API_DOMAIN_PROGRAMME_HPP
