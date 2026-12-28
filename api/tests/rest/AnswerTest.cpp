#include "answer.hpp"

#include <gtest/gtest.h>
#include <json/value.h>

#include <stdexcept>

#include "NotFoundException.hpp"
#include "OngeldigeInvoerException.hpp"

using icde::rest::run;

namespace {

template <typename Error> int statusFor() {
    const auto answer = run(200, []() -> Json::Value { throw Error{"reason"}; });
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
    EXPECT_EQ(statusFor<icde::domein::NotFoundException>(), 404);
    EXPECT_EQ(statusFor<icde::rest::ConflictException>(), 409);
    EXPECT_EQ(statusFor<icde::domein::OngeldigeInvoerException>(), 422);
}

TEST(AnswerTest, LeavesAnUnknownMistakeToDrogon) {
    EXPECT_THROW((void)run(200, []() -> Json::Value { throw std::runtime_error{"database"}; }),
                 std::runtime_error);
}

TEST(AnswerTest, RefusesAMissingFieldOrAWrongType) {
    Json::Value message;
    message["naam"] = "OOSE";

    EXPECT_EQ(icde::rest::readText(message, "naam"), "OOSE");
    EXPECT_THROW((void)icde::rest::readNumber(message, "naam"), icde::rest::BadMessageException);
    EXPECT_THROW((void)icde::rest::readText(message, "code"), icde::rest::BadMessageException);
    EXPECT_THROW((void)icde::rest::readText(Json::Value{Json::arrayValue}, "code"),
                 icde::rest::BadMessageException);
}
