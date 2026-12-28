// Pattern: Repository and Separated Interface: the data layer implements it
// (K2).

#ifndef API_DOMAIN_COURSEUNITREPOSITORY_HPP
#define API_DOMAIN_COURSEUNITREPOSITORY_HPP

#include <string>
#include <vector>

#include "CourseUnit.hpp"
#include "CourseUnitPart.hpp"

namespace icde::domain {

class Assessment;
class Criterion;
class Lesson;
class OutcomeUnit;

// Finds and stores course units (Repository, design choice K2).
// The domain owns this interface and the data layer implements it, so the
// domain does not depend on the database (Dependency Inversion Principle).
class CourseUnitRepository {
public:
    virtual ~CourseUnitRepository() = default;

    // Empty when no course unit has this code.
    [[nodiscard]] virtual CourseUnitPtr find(const std::string& code) const = 0;

    // All course units, sorted by code.
    [[nodiscard]] virtual std::vector<CourseUnitPtr> findAll() const = 0;

    [[nodiscard]] virtual std::vector<CourseUnitPartPtr>
    findSharedParts() const = 0;

    [[nodiscard]] virtual CourseUnitPartPtr findSharedPart(
        const std::string& partId
    ) const = 0;

    [[nodiscard]] virtual bool isReused(const std::string& partId) const = 0;

    // Stores what is new in the course unit: the course unit itself, outcome
    // units, parts, criteria and reuse. It never changes or deletes what is
    // already stored. Another user can have changed that in the meantime, and
    // save would undo it (K8).
    virtual void save(const CourseUnit& courseUnit) = 0;

    // Changes one field, only when it still has the oldValue (K8).
    // The field names the class and the attribute, such as "CourseUnit.name".
    // Gives false when another user changed or deleted it first.
    [[nodiscard]] virtual bool changeField(
        const std::string& objectId,
        const std::string& field,
        const std::string& oldValue,
        const std::string& newValue
    ) = 0;

    // Stores or deletes the link between a lesson and a criterion, and nothing
    // else (K12).
    virtual void linkCriterion(
        const Lesson& lesson,
        const Criterion& criterion
    ) = 0;
    virtual void unlinkCriterion(
        const Lesson& lesson,
        const Criterion& criterion
    ) = 0;

    // The same for an assessment, which has a table of its own for the links.
    virtual void linkCriterion(
        const Assessment& assessment,
        const Criterion& criterion
    ) = 0;
    virtual void unlinkCriterion(
        const Assessment& assessment,
        const Criterion& criterion
    ) = 0;

    virtual void remove(const CourseUnit& courseUnit) = 0;

    // Apart from save, because save cannot tell an object that this user
    // deleted from one that another user added.
    // One operation for all kinds of part (Polymorphism).
    virtual void removePart(const CourseUnitPart& part) = 0;
    // Removes the reference to a reused part, and the links from own parts of
    // the course unit to it. The part itself stays (K11).
    virtual void removeReusedPart(
        const CourseUnit& courseUnit,
        const CourseUnitPart& part
    ) = 0;
    virtual void removeCriterion(const Criterion& criterion) = 0;
    virtual void removeOutcomeUnit(const OutcomeUnit& outcomeUnit) = 0;
};

} // namespace icde::domain

#endif // API_DOMAIN_COURSEUNITREPOSITORY_HPP
