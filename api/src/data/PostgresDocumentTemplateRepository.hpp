// Pattern: Repository and Data Mapper, for document templates.
// Pattern: Optimistic Offline Lock in changeLayout (K8).

#ifndef API_DATA_POSTGRESDOCUMENTTEMPLATEREPOSITORY_HPP
#define API_DATA_POSTGRESDOCUMENTTEMPLATEREPOSITORY_HPP

#include <drogon/orm/DbClient.h>

#include <string>
#include <vector>

#include "DocumentTemplate.hpp"
#include "DocumentTemplateRepository.hpp"

namespace icde::data {

// The DocumentTemplateRepository that uses the table
// document_template in PostgreSQL.
class PostgresDocumentTemplateRepository
    : public domain::DocumentTemplateRepository {
public:
    explicit PostgresDocumentTemplateRepository(
        drogon::orm::DbClientPtr database
    );

    [[nodiscard]] domain::DocumentTemplatePtr find(
        const std::string& name
    ) const override;
    [[nodiscard]] std::vector<domain::DocumentTemplatePtr>
    findAll() const override;
    void save(const domain::DocumentTemplate& documentTemplate) override;
    [[nodiscard]] bool changeLayout(
        const std::string& name,
        const std::string& oldLayout,
        const std::string& newLayout
    ) override;
    void remove(const domain::DocumentTemplate& documentTemplate) override;

private:
    drogon::orm::DbClientPtr database_;
};

} // namespace icde::data

#endif // API_DATA_POSTGRESDOCUMENTTEMPLATEREPOSITORY_HPP
