#ifndef API_DOMAIN_LEARNINGOUTCOME_HPP
#define API_DOMAIN_LEARNINGOUTCOME_HPP

#include <string>

#include "CourseUnitPart.hpp"

namespace icde::domain {

class CourseUnit;

class LearningOutcome : public CourseUnitPart {
public:
    void reuseIn(CourseUnit& courseUnit) override;

private:
    int number_{};
    std::string description_;
};

} // namespace icde::domain

#endif // API_DOMAIN_LEARNINGOUTCOME_HPP
