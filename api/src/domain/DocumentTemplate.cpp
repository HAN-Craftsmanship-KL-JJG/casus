#include "DocumentTemplate.hpp"

#include <string>
#include <vector>

#include "CourseUnit.hpp"

namespace icde::domain {

// Unfinished instance operation from the class diagram.
std::vector<std::string>
// NOLINTNEXTLINE(readability-convert-member-functions-to-static)
DocumentTemplate::findMissingData(const CourseUnit& /*courseUnit*/,
                                  const std::vector<std::string>& /*parts*/) const {
    return {};
}

// Unfinished instance operation from the class diagram.
// modernize-use-string-view: the finished operation builds new text, so it returns a string.
// NOLINTNEXTLINE(readability-convert-member-functions-to-static,modernize-use-string-view)
std::string DocumentTemplate::createContent(const CourseUnit& /*courseUnit*/,
                                            const std::vector<std::string>& /*parts*/) const {
    return {};
}

} // namespace icde::domain
