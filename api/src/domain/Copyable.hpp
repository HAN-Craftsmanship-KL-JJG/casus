#ifndef API_DOMAIN_COPYABLE_HPP
#define API_DOMAIN_COPYABLE_HPP

#include <memory>

namespace icde::domain {

class CourseUnitPart;
class Planning;

class Copyable {
public:
    virtual ~Copyable() = default;

    [[nodiscard]] virtual std::shared_ptr<CourseUnitPart> copyTo(
        Planning& planning
    ) = 0;
};

} // namespace icde::domain

#endif // API_DOMAIN_COPYABLE_HPP
