// Pattern: tests the Service Layer, with a Service Stub as Repository.

#include "ManageDocumentTemplateHandler.hpp"

#include <gtest/gtest.h>

#include <string>
#include <vector>

#include "DocumentKind.hpp"
#include "FakeDocumentTemplateRepository.hpp"
#include "InvalidInputException.hpp"
#include "NotFoundException.hpp"

using icde::application::ManageDocumentTemplateHandler;
using icde::domain::DocumentKind;
using icde::domain::InvalidInputException;
using icde::domain::NotFoundException;
using Texts = std::vector<std::string>;

namespace {

class ManageDocumentTemplateHandlerTest : public testing::Test {
protected:
    icde::tests::FakeDocumentTemplateRepository templates;
    ManageDocumentTemplateHandler handler{templates};
};

} // namespace

TEST_F(ManageDocumentTemplateHandlerTest, StoresANewTemplate) {
    handler.addTemplate(
        "Plan",
        DocumentKind::ASSESSMENT_PLAN,
        {"rubric", "assessments"},
        ""
    );

    const auto stored = templates.find("Plan");
    ASSERT_NE(stored, nullptr);
    EXPECT_EQ(stored->documentKind(), DocumentKind::ASSESSMENT_PLAN);
    EXPECT_EQ(stored->parts(), (Texts{"rubric", "assessments"}));
}

TEST_F(ManageDocumentTemplateHandlerTest, RefusesANameThatIsInUse) {
    EXPECT_THROW(
        handler.addTemplate(
            "Lessons",
            DocumentKind::ASSESSMENT_PLAN,
            {"rubric"},
            ""
        ),
        InvalidInputException
    );
    EXPECT_EQ(templates.findAll().size(), 1);
}

TEST_F(ManageDocumentTemplateHandlerTest, ChangesTheLayout) {
    const std::string old = templates.find("Lessons")->layout();

    EXPECT_TRUE(handler.changeTemplate("Lessons", "layout", old, "#new"));
    EXPECT_FALSE(handler.changeTemplate("Lessons", "layout", "#other", "#new"));
}

TEST_F(ManageDocumentTemplateHandlerTest, RefusesAnInvalidChange) {
    EXPECT_THROW(
        (void)handler.changeTemplate("Lessons", "name", "Lessons", "New"),
        InvalidInputException
    );
    EXPECT_THROW(
        (void)handler.changeTemplate("Unknown", "layout", "", "#new"),
        NotFoundException
    );
}

TEST_F(ManageDocumentTemplateHandlerTest, RemovesATemplate) {
    handler.removeTemplate("Lessons");

    EXPECT_EQ(templates.find("Lessons"), nullptr);
    EXPECT_THROW(handler.removeTemplate("Lessons"), NotFoundException);
}
