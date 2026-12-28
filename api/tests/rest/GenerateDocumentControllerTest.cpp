// Pattern: tests the Remote Facade.

#include "GenerateDocumentController.hpp"

#include <gtest/gtest.h>

#include "FileType.hpp"

TEST(GenerateDocumentControllerTest, ChoosesTheFileTypeFromTheAcceptHeader) {
    using icde::domain::FileType;
    EXPECT_EQ(icde::rest::chooseFileType("*/*"), FileType::PDF);
    EXPECT_EQ(
        icde::rest::chooseFileType(icde::rest::contentType(FileType::WORD)),
        FileType::WORD
    );
}
