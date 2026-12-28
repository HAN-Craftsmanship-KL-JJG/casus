#ifndef API_DOMAIN_DOCUMENTTEMPLATE_HPP
#define API_DOMAIN_DOCUMENTTEMPLATE_HPP

#include <memory>
#include <string>
#include <vector>

#include "DocumentKind.hpp"

namespace icde::domain {

class CourseUnit;

class DocumentTemplate {
public:
    [[nodiscard]] std::vector<std::string> findMissingData(
        const CourseUnit& courseUnit,
        const std::vector<std::string>& parts
    ) const;

    [[nodiscard]] std::string createContent(
        const CourseUnit& courseUnit,
        const std::vector<std::string>& parts
    ) const;

private:
    std::string name_;
    DocumentKind documentKind_{};
    std::vector<std::string> parts_;
    std::string layout_;
};

// A short name, so a declaration fits on one line.
using DocumentTemplatePtr = std::shared_ptr<DocumentTemplate>;

} // namespace icde::domain

#endif // API_DOMAIN_DOCUMENTTEMPLATE_HPP
