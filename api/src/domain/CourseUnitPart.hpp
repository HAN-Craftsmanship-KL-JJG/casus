#ifndef API_DOMAIN_COURSEUNITPART_HPP
#define API_DOMAIN_COURSEUNITPART_HPP

#include <memory>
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

// A short name, so a declaration fits on one line.
using CourseUnitPartPtr = std::shared_ptr<CourseUnitPart>;

} // namespace icde::domain

#endif // API_DOMAIN_COURSEUNITPART_HPP
