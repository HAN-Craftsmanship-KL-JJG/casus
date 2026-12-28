#ifndef API_DOMAIN_ASSESSMENT_HPP
#define API_DOMAIN_ASSESSMENT_HPP

#include <memory>
#include <string>
#include <vector>

#include "AssessmentKind.hpp"
#include "Copyable.hpp"
#include "CourseUnitPart.hpp"

namespace icde::domain {

class Criterion;
class CourseUnit;
class Planning;

class Assessment : public CourseUnitPart, public Copyable {
public:
    [[nodiscard]] std::shared_ptr<CourseUnitPart> copyTo(
        Planning& planning
    ) override;

    void reuseIn(CourseUnit& courseUnit) override;

    [[nodiscard]] bool assesses(const Criterion& criterion) const;

    [[nodiscard]] bool includes(int week) const;

private:
    std::string name_;
    AssessmentKind kind_{};
    int startWeek_{};
    int deadlineWeek_{};
    std::vector<std::shared_ptr<Criterion>> criteria_;
};

} // namespace icde::domain

#endif // API_DOMAIN_ASSESSMENT_HPP
