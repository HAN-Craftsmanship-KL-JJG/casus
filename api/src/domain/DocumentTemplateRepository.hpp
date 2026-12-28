#ifndef API_DOMAIN_DOCUMENTTEMPLATEREPOSITORY_HPP
#define API_DOMAIN_DOCUMENTTEMPLATEREPOSITORY_HPP

#include <memory>
#include <string>
#include <vector>

namespace icde::domain {

class DocumentTemplate;

class DocumentTemplateRepository {
public:
    virtual ~DocumentTemplateRepository() = default;

    [[nodiscard]] virtual std::shared_ptr<DocumentTemplate> find(
        const std::string& name
    ) const = 0;

    [[nodiscard]] virtual std::vector<std::shared_ptr<DocumentTemplate>>
    findAll() const = 0;

    virtual void save(const DocumentTemplate& documentTemplate) = 0;
};

} // namespace icde::domain

#endif // API_DOMAIN_DOCUMENTTEMPLATEREPOSITORY_HPP
