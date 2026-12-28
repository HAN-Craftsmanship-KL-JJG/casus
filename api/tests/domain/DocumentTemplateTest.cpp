// Pattern: tests the Domain Model.

#include "DocumentTemplate.hpp"

#include <gtest/gtest.h>

#include <string>
#include <vector>

#include "DocumentKind.hpp"
#include "InvalidInputException.hpp"
#include "Planning.hpp"
#include "exampleCourseUnit.hpp"

using icde::domain::DocumentKind;
using icde::domain::DocumentTemplate;
using icde::tests::makeEmptyCourseUnit;
using icde::tests::makeExampleCourseUnit;

namespace {

DocumentTemplate makeDocumentTemplate() {
    return DocumentTemplate{{
        .name = "Everything",
        .documentKind = DocumentKind::COURSE_UNIT_DESCRIPTION,
        .parts =
            {
                "units of learning outcomes",
                "learning outcomes",
                "rubric",
                "lessons",
                "assessments",
                "assessments per week",
            },
        .layout = "",
    }};
}

bool isAccepted(
    const std::string& name,
    const std::vector<std::string>& parts
) {
    try {
        const DocumentTemplate documentTemplate{{
            .name = name,
            .documentKind = DocumentKind::ASSESSMENT_PLAN,
            .parts = parts,
            .layout = "",
        }};
        return documentTemplate.name() == name;
    } catch (const icde::domain::InvalidInputException&) {
        return false;
    }
}

} // namespace

TEST(DocumentTemplateTest, WritesAllPartsWhenTheUserChoosesNone) {
    const auto content =
        makeDocumentTemplate().createContent(*makeExampleCourseUnit("A"), {});

    EXPECT_NE(
        content.find("# Course unit description Example"),
        std::string::npos
    );
    EXPECT_NE(content.find("| Software Design | 15 |"), std::string::npos);
    EXPECT_NE(content.find("| 1 | Design |"), std::string::npos);
    EXPECT_NE(content.find("| 10 | Fully correct |"), std::string::npos);
    EXPECT_NE(content.find("| 2 | UML | Classes | C1 |"), std::string::npos);
    EXPECT_NE(
        content.find("| Case | assignment | 3 | 5 | C1 |"),
        std::string::npos
    );
    EXPECT_NE(content.find("| 4 | Case |"), std::string::npos);
}

TEST(
    DocumentTemplateTest,
    WritesTheChosenPartsInTheOrderOfTheDocumentTemplate
) {
    const auto content = makeDocumentTemplate().createContent(
        *makeExampleCourseUnit("A"),
        {"lessons", "units of learning outcomes"}
    );

    const auto outcomeUnits = content.find("## Units of learning outcomes");
    const auto lessons = content.find("## Lessons");
    ASSERT_NE(outcomeUnits, std::string::npos);
    ASSERT_NE(lessons, std::string::npos);
    EXPECT_LT(outcomeUnits, lessons);
    EXPECT_EQ(content.find("## Learning outcomes"), std::string::npos);
}

TEST(DocumentTemplateTest, NamesTheMissingData) {
    const auto missing = makeDocumentTemplate().findMissingData(
        *makeEmptyCourseUnit("A"),
        {"units of learning outcomes", "rubric", "lessons"}
    );

    EXPECT_EQ(missing, (std::vector<std::string>{"rubric", "lessons"}));
}

TEST(DocumentTemplateTest, RefusesAPartThatIsNotInTheDocumentTemplate) {
    EXPECT_THROW(
        (void)makeDocumentTemplate()
            .createContent(*makeExampleCourseUnit("A"), {"GRADES"}),
        icde::domain::InvalidInputException
    );
}

TEST(DocumentTemplateTest, KeepsMarkdownOfTheUserAsText) {
    const auto courseUnit = makeEmptyCourseUnit("A");
    (void)courseUnit->planning()
        .addLesson("C# | `#read(1)`{=typst}\nline", 1, "", {});

    const auto content =
        makeDocumentTemplate().createContent(*courseUnit, {"lessons"});

    EXPECT_NE(
        content.find(R"(C\# \| \`\#read\(1\)\`\{\=typst\} line)"),
        std::string::npos
    ) << content;
}

TEST(DocumentTemplateTest, RefusesATemplateThatCannotMakeADocument) {
    EXPECT_TRUE(isAccepted("Plan", {"assessments"}));
    EXPECT_FALSE(isAccepted(" ", {"assessments"}));
    EXPECT_FALSE(isAccepted("Plan", {}));
    EXPECT_FALSE(isAccepted("Plan", {"grades"}));
}
