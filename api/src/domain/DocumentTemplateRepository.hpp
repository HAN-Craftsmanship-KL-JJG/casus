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

    [[nodiscard]] virtual DocumentTemplatePtr find(
        const std::string& name
    ) const = 0;

    [[nodiscard]] virtual std::vector<DocumentTemplatePtr> findAll() const = 0;

    virtual void save(const DocumentTemplate& documentTemplate) = 0;
};

} // namespace icde::domain

#endif // API_DOMAIN_DOCUMENTTEMPLATEREPOSITORY_HPP
