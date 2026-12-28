// Pattern: Domain Model.
// Pattern: Identity Field for the id.

#ifndef API_DOMAIN_CRITERION_HPP
#define API_DOMAIN_CRITERION_HPP

#include <memory>
#include <string>
#include <vector>

#include "LearningOutcome.hpp"
#include "Level.hpp"

namespace icde::domain {

// The fields of a criterion.
// A struct instead of eight constructor parameters: the caller
// names each field, so two texts or two numbers cannot swap places
// without anyone noticing.
struct CriterionData {
    std::string id;
    std::string code;
    std::string name;
    int weight{};
    int minimumScore{};
    std::string explanation;
    std::vector<LevelPtr> levels;
    std::vector<LearningOutcomePtr> learningOutcomes;
};

class Criterion {
public:
    explicit Criterion(CriterionData data);

    [[nodiscard]] bool tests(const LearningOutcome& learningOutcome) const;

    // Compares the id, as CourseUnitPart does (Identity Field).
    // Two course units can use the same code for another criterion.
    [[nodiscard]] bool isSameAs(const Criterion& other) const;

    // Change one field, with the same rules as for a new criterion.
    // There is no operation for the code: the API finds a criterion by
    // its code.
    void changeName(const std::string& name);
    void changeWeight(int weight);
    void changeMinimumScore(int minimumScore);
    // May be empty, because the levels already tell what each score means.
    void changeExplanation(const std::string& explanation);

    [[nodiscard]] const std::string& id() const;
    [[nodiscard]] const std::string& code() const;
    [[nodiscard]] const std::string& name() const;
    [[nodiscard]] int weight() const;
    [[nodiscard]] int minimumScore() const;
    [[nodiscard]] const std::string& explanation() const;
    [[nodiscard]] const std::vector<LevelPtr>& levels() const;

    [[nodiscard]] const std::vector<LearningOutcomePtr>&
    learningOutcomes() const;

private:
    std::string id_;
    std::string code_;
    std::string name_;
    int weight_{};
    int minimumScore_{};
    std::string explanation_;
    std::vector<LevelPtr> levels_;
    std::vector<LearningOutcomePtr> learningOutcomes_;
};

// A short name, so a declaration fits on one line.
using CriterionPtr = std::shared_ptr<Criterion>;

} // namespace icde::domain

#endif // API_DOMAIN_CRITERION_HPP
