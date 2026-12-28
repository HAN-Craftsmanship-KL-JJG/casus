// Pattern: tests the Repository.

#include "PostgresDocumentTemplateRepository.hpp"

#include <drogon/orm/DbClient.h>
#include <gtest/gtest.h>

#include <cstdlib>
#include <string>
#include <vector>

#include "DocumentKind.hpp"
#include "DocumentTemplate.hpp"
#include "connectDatabase.hpp"

// An integration test, see PostgresCourseUnitRepositoryTest.cpp.
TEST(PostgresDocumentTemplateRepositoryTest, StoresChangesAndLoadsATemplate) {
    // NOLINTNEXTLINE(concurrency-mt-unsafe): one thread
    if (std::getenv("PGHOST") == nullptr) {
        GTEST_SKIP()
            << "PGHOST is not set, so there is no database to test with";
    }
    const auto database = icde::data::connectDatabase(1);
    icde::data::PostgresDocumentTemplateRepository documentTemplates{database};
    const std::string cleanUp =
        "DELETE FROM document_template WHERE name = 'TEST'";
    database->execSqlSync(cleanUp);

    documentTemplates.save(
        icde::domain::DocumentTemplate{{
            .name = "TEST",
            .documentKind = icde::domain::DocumentKind::ASSESSMENT_PLAN,
            .parts = {"lessons", "rubric"},
            .layout = "#set text(size: 11pt)",
        }}
    );
    // The second change has the old layout, so it comes too late (K8).
    EXPECT_TRUE(documentTemplates.changeLayout(
        "TEST",
        "#set text(size: 11pt)",
        "#pagebreak()"
    ));
    EXPECT_FALSE(documentTemplates
                     .changeLayout("TEST", "#set text(size: 11pt)", "#other"));
    const auto documentTemplate = documentTemplates.find("TEST");
    database->execSqlSync(cleanUp);

    ASSERT_NE(documentTemplate, nullptr);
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
