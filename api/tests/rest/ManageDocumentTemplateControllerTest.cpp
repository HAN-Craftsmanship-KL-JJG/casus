// Pattern: tests the Remote Facade.

#include "ManageDocumentTemplateController.hpp"

#include <gtest/gtest.h>
#include <json/value.h>

#include <string>

#include "DocumentKind.hpp"
#include "FakeDocumentTemplateRepository.hpp"
#include "InvalidInputException.hpp"
#include "ManageDocumentTemplateHandler.hpp"
#include "answer.hpp"

using icde::rest::ManageDocumentTemplateController;

namespace {

class ManageDocumentTemplateControllerTest : public testing::Test {
protected:
    icde::tests::FakeDocumentTemplateRepository templates;
    icde::application::ManageDocumentTemplateHandler handler{templates};
    ManageDocumentTemplateController controller{handler};
};

Json::Value makeMessage(const std::string& kind) {
    Json::Value message;
    message["name"] = "Form";
    message["documentKind"] = kind;
    message["parts"].append("rubric");
    message["layout"] = "";
    return message;
}

} // namespace

TEST_F(ManageDocumentTemplateControllerTest, AddsATemplateFromTheMessage) {
    controller.addTemplate(makeMessage("ASSESSMENT_FORM"));

    ASSERT_NE(templates.find("Form"), nullptr);
    EXPECT_EQ(
        templates.find("Form")->documentKind(),
        icde::domain::DocumentKind::ASSESSMENT_FORM
    );
}

TEST_F(ManageDocumentTemplateControllerTest, RefusesAWrongMessage) {
    EXPECT_THROW(
        controller.addTemplate(makeMessage("LETTER")),
        icde::rest::BadMessageException
    );
    // The name is a part of the path, so it has no slash.
    auto withSlash = makeMessage("ASSESSMENT_FORM");
    withSlash["name"] = "A/B";
    EXPECT_THROW(
        controller.addTemplate(withSlash),
        icde::domain::InvalidInputException
    );
}

TEST_F(ManageDocumentTemplateControllerTest, GivesAConflictForAnOldLayout) {
    Json::Value message;
    message["field"] = "layout";
    message["oldValue"] = "#other";
    message["newValue"] = "#new";

    EXPECT_THROW(
        controller.changeTemplate("Lessons", message),
        icde::rest::ConflictException
    );
}
