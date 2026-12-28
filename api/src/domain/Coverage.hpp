#ifndef API_DOMAIN_COVERAGE_HPP
#define API_DOMAIN_COVERAGE_HPP

#include <memory>
#include <vector>

namespace icde::domain {

class Criterion;
class LearningOutcome;
class Lesson;
class Assessment;

class Coverage {
public:
    [[nodiscard]] bool isComplete() const;

    void merge(const Coverage& other);

private:
    std::shared_ptr<LearningOutcome> learningOutcome_;
    std::vector<std::shared_ptr<Criterion>> criteria_;
    std::vector<std::shared_ptr<Assessment>> assessments_;
    std::vector<std::shared_ptr<Lesson>> lessons_;
};

} // namespace icde::domain

#endif // API_DOMAIN_COVERAGE_HPP
