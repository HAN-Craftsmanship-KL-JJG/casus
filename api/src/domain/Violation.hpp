#ifndef API_DOMAIN_VIOLATION_HPP
#define API_DOMAIN_VIOLATION_HPP

#include <memory>
#include <string>
#include <vector>

namespace icde::domain {

class Criterion;
class CourseUnitPart;

class Violation {
public:
    [[nodiscard]] bool concerns(const CourseUnitPart& part) const;

private:
    std::string rule_;
    std::string message_;
    std::vector<std::shared_ptr<CourseUnitPart>> parts_;
    std::shared_ptr<Criterion> criterion_;
};

} // namespace icde::domain

#endif // API_DOMAIN_VIOLATION_HPP
