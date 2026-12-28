// Pattern: tests the checks of the Domain Model.

#include "validation.hpp"

#include <gtest/gtest.h>

#include <string>

#include "InvalidInputException.hpp"

using icde::domain::InvalidInputException;
using icde::domain::requireCode;
using icde::domain::requireName;
using icde::domain::requirePositive;

namespace {

constexpr int maximumCodeLength = 50;
constexpr int maximumNameLength = 255;
constexpr int maximumNumber = 999'999;

std::string repeat(const std::string& letter, int count) {
    std::string text;
    for (int index = 0; index < count; ++index) {
        text += letter;
    }
    return text;
}

TEST(ValidationTest, ACodeAndANameCanHaveTheMaximumLength) {
    EXPECT_NO_THROW(
        requireCode("The code", std::string(maximumCodeLength, 'a'))
    );
    EXPECT_NO_THROW(
        requireName("The name", std::string(maximumNameLength, 'a'))
    );
}

TEST(ValidationTest, ALongerCodeOrNameIsRefused) {
    EXPECT_THROW(
        requireCode("The code", std::string(maximumCodeLength + 1, 'a')),
        InvalidInputException
    );
    EXPECT_THROW(
        requireName("The name", std::string(maximumNameLength + 1, 'a')),
        InvalidInputException
    );
}

TEST(ValidationTest, AnEmptyCodeOrNameIsRefused) {
    EXPECT_THROW(requireCode("The code", " "), InvalidInputException);
    EXPECT_THROW(requireName("The name", ""), InvalidInputException);
}

TEST(ValidationTest, ALetterOfTwoBytesCountsAsOneCharacter) {
    const std::string code = repeat("é", maximumCodeLength);
    EXPECT_NO_THROW(requireCode("The code", code));
    EXPECT_THROW(requireCode("The code", code + "é"), InvalidInputException);
}

TEST(ValidationTest, ANumberIsFromOneToTheMaximum) {
    EXPECT_NO_THROW(requirePositive("The weight", maximumNumber));
    EXPECT_THROW(requirePositive("The weight", 0), InvalidInputException);
    EXPECT_THROW(
        requirePositive("The weight", maximumNumber + 1),
        InvalidInputException
    );
}

} // namespace
