#ifndef API_APPLICATION_REUSEPARTHANDLER_HPP
#define API_APPLICATION_REUSEPARTHANDLER_HPP

#include <memory>
#include <string>
#include <vector>

#include "CourseUnitRepository.hpp"

namespace icde::domain {
class CourseUnitPart;
} // namespace icde::domain

namespace icde::application {

class ReusePartHandler {
public:
    explicit ReusePartHandler(domain::CourseUnitRepository& courseUnits);

    [[nodiscard]] std::vector<std::shared_ptr<domain::CourseUnitPart>>
    getSharedParts(const std::string& courseUnitCode) const;

    void reusePart(
        const std::string& courseUnitCode,
        const std::string& partId
    );

    void copyPart(const std::string& courseUnitCode, const std::string& partId);

private:
    domain::CourseUnitRepository* courseUnits_;
};

} // namespace icde::application

#endif // API_APPLICATION_REUSEPARTHANDLER_HPP
