// Pattern: tests the Service Layer, with a Service Stub as Repository.

#include "GenerateDocumentHandler.hpp"

#include <gtest/gtest.h>

#include <cstddef>
#include <memory>
#include <string>
#include <vector>

#include "DocumentConverter.hpp"
#include "DocumentKind.hpp"
#include "DocumentTemplate.hpp"
#include "DocumentTemplateRepository.hpp"
#include "FakeCourseUnitRepository.hpp"
#include "FileType.hpp"
#include "InvalidInputException.hpp"
#include "NotFoundException.hpp"
#include "exampleCourseUnit.hpp"

using icde::application::GenerateDocumentHandler;
using icde::domain::DocumentTemplate;
using icde::domain::FileType;

namespace {

class FakeDocumentTemplates : public icde::domain::DocumentTemplateRepository {
public:
    [[nodiscard]] icde::domain::DocumentTemplatePtr find(
        const std::string& name
    ) const override {
        return name == documentTemplate_->name() ? documentTemplate_ : nullptr;
    }
    [[nodiscard]] std::vector<icde::domain::DocumentTemplatePtr>
    findAll() const override {
        return {documentTemplate_};
    }
    void save(const DocumentTemplate& /*documentTemplate*/) override {}

private:
    icde::domain::DocumentTemplatePtr documentTemplate_ =
        std::make_shared<DocumentTemplate>(icde::domain::DocumentTemplateData{
            .name = "Lessons",
            .documentKind = icde::domain::DocumentKind::COURSE_UNIT_DESCRIPTION,
            .parts = {"lessons"},
            .layout = "#set text(size: 11pt)",
        });
};

// Remembers what it gets, so the test needs no documentserver.
class FakeConverter : public icde::domain::DocumentConverter {
public:
    [[nodiscard]] std::vector<std::byte> convert(
        const std::string& content,
        const std::string& layout,
        FileType fileType
    ) const override {
        received_ = content;
        receivedLayout_ = layout;
        receivedType_ = fileType;
        return {std::byte{1}, std::byte{2}};
    }

    [[nodiscard]] const std::string& received() const {
        return received_;
    }
    [[nodiscard]] const std::string& receivedLayout() const {
        return receivedLayout_;
    }
    [[nodiscard]] FileType receivedType() const {
        return receivedType_;
    }

private:
    // mutable, because convert is const in the interface.
    mutable std::string received_;
    mutable std::string receivedLayout_;
    mutable FileType receivedType_{};
};

class GenerateDocumentHandlerTest : public testing::Test {
protected:
    icde::tests::FakeCourseUnitRepository courseUnits{{
        icde::tests::makeExampleCourseUnit("A"),
        icde::tests::makeEmptyCourseUnit("B"),
    }};
    FakeDocumentTemplates documentTemplates;
    FakeConverter converter;
    GenerateDocumentHandler handler{courseUnits, documentTemplates, converter};
};

} // namespace

TEST_F(GenerateDocumentHandlerTest, GivesContentAndLayoutToTheConverter) {
    const auto file = handler.generate("A", "Lessons", {}, FileType::WORD);

    EXPECT_EQ(file.size(), 2);
    EXPECT_NE(converter.received().find("UML"), std::string::npos);
    EXPECT_EQ(converter.receivedLayout(), "#set text(size: 11pt)");
    EXPECT_EQ(converter.receivedType(), FileType::WORD);
}

TEST_F(GenerateDocumentHandlerTest, MakesNoDocumentWhenDataIsMissing) {
    EXPECT_THROW(
        (void)handler.generate("B", "Lessons", {}, FileType::PDF),
        icde::domain::InvalidInputException
    );
    EXPECT_THROW(
        (void)handler.generate("A", "Unknown", {}, FileType::PDF),
        icde::domain::NotFoundException
    );
    EXPECT_TRUE(converter.received().empty());
}
