#ifndef API_DOMAIN_COURSEUNITREPOSITORY_HPP
#define API_DOMAIN_COURSEUNITREPOSITORY_HPP

#include <memory>
#include <string>
#include <vector>

namespace icde::domain {

class CourseUnit;
class CourseUnitPart;

class CourseUnitRepository {
public:
    virtual ~CourseUnitRepository() = default;
    [[nodiscard]] virtual std::shared_ptr<CourseUnit> find(const std::string& code) const = 0;
    [[nodiscard]] virtual std::vector<std::shared_ptr<CourseUnitPart>> findSharedParts() const = 0;
    [[nodiscard]] virtual std::shared_ptr<CourseUnitPart>
    findSharedPart(const std::string& partId) const = 0;
    [[nodiscard]] virtual bool isReused(const std::string& partId) const = 0;
    virtual void save(const CourseUnit& courseUnit) = 0;
    [[nodiscard]] virtual bool changeField(const std::string& objectId, const std::string& field,
                                           const std::string& oldValue,
                                           const std::string& newValue) = 0;
    virtual void remove(const CourseUnit& courseUnit) = 0;
};

} // namespace icde::domain

#endif // API_DOMAIN_COURSEUNITREPOSITORY_HPP
