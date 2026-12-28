// Pattern: Domain Model, Creator of its learning outcomes (K7).
// Pattern: Identity Field for the id.

#ifndef API_DOMAIN_OUTCOMEUNIT_HPP
#define API_DOMAIN_OUTCOMEUNIT_HPP

#include <memory>
#include <string>
#include <vector>

#include "CourseUnitPart.hpp"
#include "LearningOutcome.hpp"

namespace icde::domain {

class OutcomeUnit {
public:
    // The id is empty for a new outcome unit, see PartData.
    OutcomeUnit(
        std::string outcomeUnitId,
        int credits,
        const std::string& name,
        std::vector<LearningOutcomePtr> learningOutcomes = {}
    );

    [[nodiscard]] LearningOutcomePtr addLearningOutcome(
        int number,
        const std::string& description
    );

    // Tells if the part was found, so CourseUnit does not need to test
    // the kind of the part (K9).
    [[nodiscard]] bool remove(const CourseUnitPart& part);

    [[nodiscard]] const std::string& id() const;
    [[nodiscard]] const std::string& name() const;
    [[nodiscard]] int credits() const;

    [[nodiscard]] const std::vector<LearningOutcomePtr>&
    learningOutcomes() const;

private:
    std::string id_;
    std::string name_;
    int credits_{};
    std::vector<LearningOutcomePtr> learningOutcomes_;
};

// A short name, so a declaration fits on one line.
using OutcomeUnitPtr = std::shared_ptr<OutcomeUnit>;

} // namespace icde::domain

#endif // API_DOMAIN_OUTCOMEUNIT_HPP
