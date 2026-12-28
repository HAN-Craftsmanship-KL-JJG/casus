#include "Documentsjabloon.hpp"

#include <gtest/gtest.h>

#include <string>
#include <vector>

#include "OWE.hpp"
#include "OngeldigeInvoerException.hpp"
#include "Planning.hpp"
#include "SoortDocument.hpp"
#include "exampleOWE.hpp"

using icde::domein::Documentsjabloon;
using icde::domein::SoortDocument;
using icde::tests::makeEmptyOWE;
using icde::tests::makeExampleOWE;

namespace {

Documentsjabloon makeSjabloon() {
    return Documentsjabloon{{
        .naam = "Everything",
        .soortDocument = SoortDocument::OWE_BESCHRIJVING,
        .onderdelen =
            {
                "units of learning outcomes",
                "learning outcomes",
                "rubric",
                "lessons",
                "assessments",
                "assessments per week",
            },
        .opmaak = "",
    }};
}

} // namespace

TEST(DocumentsjabloonTest, WritesAllOnderdelenWhenTheUserChoosesNone) {
    const auto content = makeSjabloon().maakInhoud(*makeExampleOWE("A"), {});

    EXPECT_NE(content.find("# Course unit description Example"), std::string::npos);
    EXPECT_NE(content.find("| Software Design | 15 |"), std::string::npos);
    EXPECT_NE(content.find("| 1 | Design |"), std::string::npos);
    EXPECT_NE(content.find("| 10 | Fully correct |"), std::string::npos);
    EXPECT_NE(content.find("| 2 | UML | Classes | C1 |"), std::string::npos);
    EXPECT_NE(content.find("| Case | assignment | 3 | 5 | C1 |"), std::string::npos);
    EXPECT_NE(content.find("| 4 | Case |"), std::string::npos);
}

TEST(DocumentsjabloonTest, WritesTheChosenOnderdelenInTheOrderOfTheSjabloon) {
    const auto content =
        makeSjabloon().maakInhoud(*makeExampleOWE("A"), {"lessons", "units of learning outcomes"});

    const auto evls = content.find("## Units of learning outcomes (EVL)");
    const auto lessen = content.find("## Lessons");
    ASSERT_NE(evls, std::string::npos);
    ASSERT_NE(lessen, std::string::npos);
    EXPECT_LT(evls, lessen);
    EXPECT_EQ(content.find("## Learning outcomes"), std::string::npos);
}

TEST(DocumentsjabloonTest, NamesTheMissingData) {
    const auto missing = makeSjabloon().zoekOntbrekendeGegevens(
        *makeEmptyOWE("A"), {"units of learning outcomes", "rubric", "lessons"});

    EXPECT_EQ(missing, (std::vector<std::string>{"rubric", "lessons"}));
}

TEST(DocumentsjabloonTest, RefusesAnOnderdeelThatIsNotInTheSjabloon) {
    EXPECT_THROW((void)makeSjabloon().maakInhoud(*makeExampleOWE("A"), {"GRADES"}),
                 icde::domein::OngeldigeInvoerException);
}

TEST(DocumentsjabloonTest, KeepsMarkdownOfTheUserAsText) {
    const auto owe = makeEmptyOWE("A");
    (void)owe->planning().toevoegenLes("C# | `#read(1)`{=typst}\nline", 1, "", {});

    const auto content = makeSjabloon().maakInhoud(*owe, {"lessons"});

    EXPECT_NE(content.find(R"(C\# \| \`\#read\(1\)\`\{\=typst\} line)"), std::string::npos)
        << content;
}
