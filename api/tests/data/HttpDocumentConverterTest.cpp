// Pattern: tests the Adapter and Gateway.

#include "HttpDocumentConverter.hpp"

#include <gtest/gtest.h>

#include <cstddef>
#include <stdexcept>
#include <string>
#include <vector>

#include "FakeDocumentserver.hpp"
#include "FileType.hpp"

namespace {

std::string readText(const std::vector<std::byte>& file) {
    std::string text;
    for (const std::byte value : file) {
        text += static_cast<char>(value);
    }
    return text;
}

} // namespace

TEST(HttpDocumentConverterTest, SendsTheLayoutAndTheContent) {
    icde::tests::FakeDocumentserver::start();
    const icde::data::HttpDocumentConverter converter{
        icde::tests::FakeDocumentserver::url
    };

    const auto pdf = converter.convert(
        "# Lessons",
        "#pagebreak()",
        icde::domain::FileType::PDF
    );
    const auto word =
        converter.convert("# Lessons", "", icde::domain::FileType::WORD);

    EXPECT_EQ(
        readText(pdf),
        "/convert/pdf\n```{=typst}\n#pagebreak()\n```\n\n# Lessons"
    );
    EXPECT_TRUE(readText(word).starts_with("/convert/docx\n"));
}

TEST(HttpDocumentConverterTest, ReportsADocumentserverThatIsNotThere) {
    // No program listens on port 1.
    const icde::data::HttpDocumentConverter converter{"http://127.0.0.1:1"};

    EXPECT_THROW(
        (void)converter.convert("# Lessons", "", icde::domain::FileType::PDF),
        std::runtime_error
    );
}
