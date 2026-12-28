// Pattern: tests the Repository.

#include "PostgresDocumentTemplateRepository.hpp"

#include <gtest/gtest.h>

#include <cstdlib>
#include <memory>
#include <string>
#include <vector>

#include "DocumentKind.hpp"
#include "DocumentTemplate.hpp"
#include "connectDatabase.hpp"

namespace {

// An integration test, see PostgresCourseUnitRepositoryTest.cpp.
class PostgresDocumentTemplateRepositoryTest : public testing::Test {
protected:
    void SetUp() override {
        // NOLINTNEXTLINE(concurrency-mt-unsafe): one thread
        if (std::getenv("PGHOST") == nullptr) {
            GTEST_SKIP()
                << "PGHOST is not set, so there is no database to test with";
        }
        const auto database = icde::data::connectDatabase(1);
        database->execSqlSync(
            "DELETE FROM document_template WHERE name = 'TEST'"
        );
        documentTemplates_ =
            std::make_unique<icde::data::PostgresDocumentTemplateRepository>(
                database
            );
    }

    [[nodiscard]] icde::data::PostgresDocumentTemplateRepository&
    documentTemplates() const {
        return *documentTemplates_;
    }

private:
    std::unique_ptr<icde::data::PostgresDocumentTemplateRepository>
        documentTemplates_;
};

} // namespace

TEST_F(
    PostgresDocumentTemplateRepositoryTest,
    StoresChangesAndRemovesATemplate
) {
    documentTemplates().save(
        icde::domain::DocumentTemplate{{
            .name = "TEST",
            .documentKind = icde::domain::DocumentKind::ASSESSMENT_PLAN,
            .parts = {"lessons", "rubric"},
            .layout = "#set text(size: 11pt)",
        }}
    );
    // The second change has the old layout, so it comes too late (K8).
    EXPECT_TRUE(
        documentTemplates()
            .changeLayout("TEST", "#set text(size: 11pt)", "#pagebreak()")
    );
    EXPECT_FALSE(
        documentTemplates()
            .changeLayout("TEST", "#set text(size: 11pt)", "#other")
    );
    const auto documentTemplate = documentTemplates().find("TEST");
    ASSERT_NE(documentTemplate, nullptr);
    documentTemplates().remove(*documentTemplate);

    EXPECT_EQ(documentTemplates().find("TEST"), nullptr);
    EXPECT_EQ(
        documentTemplate->documentKind(),
        icde::domain::DocumentKind::ASSESSMENT_PLAN
    );
    EXPECT_EQ(
        documentTemplate->parts(),
        (std::vector<std::string>{"lessons", "rubric"})
    );
    EXPECT_EQ(documentTemplate->layout(), "#pagebreak()");
}
