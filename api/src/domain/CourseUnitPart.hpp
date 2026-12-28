// Pattern: Domain Model, the base class of the four kinds of part
// (Polymorphism, K6).
// Pattern: Identity Field for the id.

#ifndef API_DOMAIN_COURSEUNITPART_HPP
#define API_DOMAIN_COURSEUNITPART_HPP

#include <memory>
#include <string>

namespace icde::domain {

class CourseUnit;

// What every part has in the database.
// A new part has an empty id: the database makes the id
// when it stores the part.
struct PartData {
    std::string id;
    bool shared{};
};

// The part of a course unit that other course units can reuse.
// An abstract base class, because sharing and reuse work the same for
// all four kinds (D2).
// enable_shared_from_this lets reuseIn give the course unit this same
// object, not a copy (BR6).
class CourseUnitPart : public std::enable_shared_from_this<CourseUnitPart> {
public:
    explicit CourseUnitPart(PartData data);

    virtual ~CourseUnitPart() = default;

    void share();

    // Each kind chooses the list of the course unit it belongs in.
    // So the handler does not test the kind (Polymorphism, design
    // choice K6).
    // Only the data layer knows the kinds, because each has its own table.
    virtual void reuseIn(CourseUnit& courseUnit) = 0;

    // For the user interface: the kind, such as LESSON, and a text to
    // recognise the part by.
    [[nodiscard]] virtual std::string kind() const = 0;
    [[nodiscard]] virtual std::string title() const = 0;

    [[nodiscard]] const std::string& id() const;
    [[nodiscard]] bool isShared() const;

    // Compares the id, not the address (Identity Field).
    // The repository can load the same part twice, once for each
    // course unit that uses it.
    [[nodiscard]] bool isSameAs(const CourseUnitPart& other) const;

private:
    std::string id_;
    bool shared_{};
};

// A short name, so a declaration fits on one line.
using CourseUnitPartPtr = std::shared_ptr<CourseUnitPart>;

} // namespace icde::domain

#endif // API_DOMAIN_COURSEUNITPART_HPP
