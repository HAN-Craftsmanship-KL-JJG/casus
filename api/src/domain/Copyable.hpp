// Pattern: Domain Model, the interface of the parts that can be copied
// (Polymorphism, K6).

#ifndef API_DOMAIN_COPYABLE_HPP
#define API_DOMAIN_COPYABLE_HPP

#include "CourseUnitPart.hpp"

namespace icde::domain {

class Planning;

class Copyable {
public:
    virtual ~Copyable() = default;

    [[nodiscard]] virtual CourseUnitPartPtr copyTo(Planning& planning) = 0;
};

} // namespace icde::domain

#endif // API_DOMAIN_COPYABLE_HPP
