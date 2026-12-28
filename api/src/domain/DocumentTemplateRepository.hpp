// Pattern: Repository and Separated Interface: the data layer implements it
// (K2).

#ifndef API_DOMAIN_DOCUMENTTEMPLATEREPOSITORY_HPP
#define API_DOMAIN_DOCUMENTTEMPLATEREPOSITORY_HPP

#include <string>
#include <vector>

#include "DocumentTemplate.hpp"

namespace icde::domain {

class DocumentTemplateRepository {
public:
    virtual ~DocumentTemplateRepository() = default;

    // Empty when no template has this name.
    [[nodiscard]] virtual DocumentTemplatePtr find(
        const std::string& name
    ) const = 0;

    // All templates, sorted by name.
    [[nodiscard]] virtual std::vector<DocumentTemplatePtr> findAll() const = 0;

    // Stores a new template.
    virtual void save(const DocumentTemplate& documentTemplate) = 0;

    // Changes the layout, only when it still has the oldLayout (K8).
    // Gives false when another user changed it first.
    // No changeField as in CourseUnitRepository, because the layout is the
    // only field that can change.
    [[nodiscard]] virtual bool changeLayout(
        const std::string& name,
        const std::string& oldLayout,
        const std::string& newLayout
    ) = 0;

    // Does nothing when another user already removed the template.
    virtual void remove(const DocumentTemplate& documentTemplate) = 0;
};

} // namespace icde::domain

#endif // API_DOMAIN_DOCUMENTTEMPLATEREPOSITORY_HPP
