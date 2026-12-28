// Pattern: Repository and Data Mapper, for document templates.
// Pattern: Optimistic Offline Lock in changeLayout (K8).

#include "PostgresDocumentTemplateRepository.hpp"

#include <drogon/orm/DbClient.h>
#include <drogon/orm/Row.h>

#include <map>
#include <memory>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

#include "DocumentKind.hpp"
#include "DocumentTemplate.hpp"
#include "joinTexts.hpp"

namespace icde::data {

namespace {

// The name of each DocumentKind in the database. One table for
// reading and writing.
const std::map<std::string, domain::DocumentKind>& kindNames() {
    static const std::map<std::string, domain::DocumentKind> all{
        {
            "COURSE_UNIT_DESCRIPTION",
            domain::DocumentKind::COURSE_UNIT_DESCRIPTION,
        },
        {
            "OUTCOME_UNIT_DESCRIPTION",
            domain::DocumentKind::OUTCOME_UNIT_DESCRIPTION,
        },
        {"ASSESSMENT_PLAN", domain::DocumentKind::ASSESSMENT_PLAN},
        {"ASSESSMENT_FORM", domain::DocumentKind::ASSESSMENT_FORM},
    };
    return all;
}

std::string nameOf(domain::DocumentKind wanted) {
    for (const auto& [name, kind] : kindNames()) {
        if (kind == wanted) {
            return name;
        }
    }
    throw std::logic_error{"This DocumentKind has no name in the database"};
}

// PostgreSQL turns the JSON list of parts into one text with commas, so this
// file needs no JSON library.
constexpr const char* selectTemplates =
    R"(SELECT name, document_kind, COALESCE(layout, '') AS layout,
           array_to_string(
               ARRAY(SELECT jsonb_array_elements_text(parts)), ','
           ) AS parts
       FROM document_template )";

domain::DocumentTemplatePtr makeDocumentTemplate(const drogon::orm::Row& row) {
    std::vector<std::string> parts;
    std::istringstream list{row.at("parts").as<std::string>()};
    for (std::string part; std::getline(list, part, ',');) {
        parts.push_back(part);
    }
    return std::make_shared<domain::DocumentTemplate>(
        domain::DocumentTemplateData{
            .name = row.at("name").as<std::string>(),
            .documentKind =
                kindNames().at(row.at("document_kind").as<std::string>()),
            .parts = std::move(parts),
            .layout = row.at("layout").as<std::string>(),
        }
    );
}

} // namespace

PostgresDocumentTemplateRepository::PostgresDocumentTemplateRepository(
    drogon::orm::DbClientPtr database
)
    : database_(std::move(database)) {}

domain::DocumentTemplatePtr PostgresDocumentTemplateRepository::find(
    const std::string& name
) const {
    const auto rows = database_->execSqlSync(
        std::string{selectTemplates} + "WHERE name = $1",
        name
    );
    return rows.empty() ? nullptr : makeDocumentTemplate(rows.at(0));
}

std::vector<domain::DocumentTemplatePtr>
PostgresDocumentTemplateRepository::findAll() const {
    std::vector<domain::DocumentTemplatePtr> documentTemplates;
    for (const auto& row : database_->execSqlSync(
             std::string{selectTemplates} + "ORDER BY name"
         )) {
        documentTemplates.push_back(makeDocumentTemplate(row));
    }
    return documentTemplates;
}

void PostgresDocumentTemplateRepository::save(
    const domain::DocumentTemplate& documentTemplate
) {
    const std::string parts = domain::joinTexts(documentTemplate.parts(), ",");
    database_->execSqlSync(
        "INSERT INTO document_template (name, document_kind, parts, layout) "
        "VALUES ($1, $2, to_jsonb(string_to_array($3, ',')), $4)",
        documentTemplate.name(),
        nameOf(documentTemplate.documentKind()),
        parts,
        documentTemplate.layout()
    );
}

// Compares and writes in one statement, as changeField of
// PostgresCourseUnitRepository does.
// The user sees a layout without value as an empty text.
bool PostgresDocumentTemplateRepository::changeLayout(
    // NOLINTNEXTLINE(bugprone-easily-swappable-parameters)
    const std::string& name,
    const std::string& oldLayout,
    const std::string& newLayout
) {
    const auto result = database_->execSqlSync(
        "UPDATE document_template SET layout = $3 "
        "WHERE name = $1 AND COALESCE(layout, '') = $2",
        name,
        oldLayout,
        newLayout
    );
    return result.affectedRows() == 1;
}

void PostgresDocumentTemplateRepository::remove(
    const domain::DocumentTemplate& documentTemplate
) {
    database_->execSqlSync(
        "DELETE FROM document_template WHERE name = $1",
        documentTemplate.name()
    );
}

} // namespace icde::data
