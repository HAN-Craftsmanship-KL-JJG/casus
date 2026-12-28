#ifndef API_DOMAIN_LESSON_HPP
#define API_DOMAIN_LESSON_HPP

#include <memory>
#include <string>
#include <vector>

#include "Copyable.hpp"
#include "CourseUnitPart.hpp"

namespace icde::domain {

class Criterion;
class CourseUnit;
class Planning;

class Lesson : public CourseUnitPart, public Copyable {
public:
    [[nodiscard]] std::shared_ptr<CourseUnitPart> copyTo(
        Planning& planning
    ) override;

    void reuseIn(CourseUnit& courseUnit) override;

    [[nodiscard]] bool hasCriteria() const;

    [[nodiscard]] bool covers(const Criterion& criterion) const;

private:
    std::string name_;
    int week_{};
    std::string description_;
    std::vector<std::shared_ptr<Criterion>> criteria_;
};

} // namespace icde::domain

#endif // API_DOMAIN_LESSON_HPP
