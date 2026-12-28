#ifndef API_DOMAIN_COURSEUNITPART_HPP
#define API_DOMAIN_COURSEUNITPART_HPP

#include <string>

namespace icde::domain {

class CourseUnit;

class CourseUnitPart {
public:
    virtual ~CourseUnitPart() = default;

    void share();

    virtual void reuseIn(CourseUnit& courseUnit) = 0;

private:
    std::string id_;
    bool shared_{};
};

} // namespace icde::domain

#endif // API_DOMAIN_COURSEUNITPART_HPP
