// Pattern: tests the Remote Facade.

#include "answer.hpp"

#include <gtest/gtest.h>
#include <json/value.h>

#include <stdexcept>
#include <string>
#include <vector>

#include "InvalidInputException.hpp"
#include "NotFoundException.hpp"

using icde::rest::run;

namespace {

template <typename Error> int statusFor() {
    const auto answer =
        run(200, []() -> Json::Value { throw Error{"reason"}; });
    EXPECT_EQ(answer.body["message"].asString(), "reason");
    return answer.status;
}

} // namespace

TEST(AnswerTest, GivesTheResult) {
    const auto answer = run(201, [] { return Json::Value{"good"}; });

    EXPECT_EQ(answer.status, 201);
    EXPECT_EQ(answer.body.asString(), "good");
}

TEST(AnswerTest, GivesEachMistakeItsStatusCode) {
    EXPECT_EQ(statusFor<icde::rest::BadMessageException>(), 400);
    EXPECT_EQ(statusFor<icde::domain::NotFoundException>(), 404);
    EXPECT_EQ(statusFor<icde::rest::ConflictException>(), 409);
    EXPECT_EQ(statusFor<icde::domain::InvalidInputException>(), 422);
}

TEST(AnswerTest, LeavesAnUnknownMistakeToDrogon) {
    EXPECT_THROW(
        (void)
            run(200,
                []() -> Json::Value { throw std::runtime_error{"database"}; }),
        std::runtime_error
    );
}

TEST(AnswerTest, RefusesAMissingFieldOrAWrongType) {
    Json::Value message;
    message["name"] = "OOSE";

    EXPECT_EQ(icde::rest::readText(message, "name"), "OOSE");
    EXPECT_THROW(
        (void)icde::rest::readNumber(message, "name"),
        icde::rest::BadMessageException
    );
    EXPECT_THROW(
        (void)icde::rest::readText(message, "code"),
        icde::rest::BadMessageException
    );
    EXPECT_THROW(
        (void)icde::rest::readText(Json::Value{Json::arrayValue}, "code"),
        icde::rest::BadMessageException
    );
}

TEST(AnswerTest, ReadsAList) {
    Json::Value message;
    message["codes"].append("C1");
    message["numbers"].append(2);

    EXPECT_EQ(
        icde::rest::readTexts(message, "codes"),
        std::vector<std::string>{"C1"}
    );
    EXPECT_EQ(icde::rest::readNumbers(message, "numbers"), std::vector<int>{2});
}

TEST(AnswerTest, RefusesAListWithAWrongType) {
    Json::Value message;
    message["name"] = "OOSE";
    message["codes"].append("C1");
    message["numbers"].append(2);

    EXPECT_THROW(
        (void)icde::rest::readList(message, "name"),
        icde::rest::BadMessageException
    );
    EXPECT_THROW(
        (void)icde::rest::readTexts(message, "numbers"),
        icde::rest::BadMessageException
    );
    EXPECT_THROW(
        (void)icde::rest::readNumbers(message, "codes"),
        icde::rest::BadMessageException
    );
}
