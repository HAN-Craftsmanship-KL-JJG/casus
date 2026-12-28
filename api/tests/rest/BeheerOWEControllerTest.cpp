#include "BeheerOWEController.hpp"

#include <gtest/gtest.h>
#include <json/value.h>

#include <string>
#include <vector>

#include "BeheerOWEHandler.hpp"
#include "Bestandstype.hpp"
#include "FakeOWERepository.hpp"
#include "FakeOpleidingRepository.hpp"
#include "GenereerDocumentController.hpp"
#include "OngeldigeInvoerException.hpp"
#include "Opleiding.hpp"
#include "answer.hpp"
#include "exampleOWE.hpp"

namespace {

constexpr int studiepunten = 15;
constexpr int aantalWeken = 8;

class BeheerOWEControllerTest : public testing::Test {
protected:
    icde::tests::FakeOpleidingRepository opleidingen{{icde::domein::Opleiding{"HBO-ICT"}}};
    icde::tests::FakeOWERepository owes{{icde::tests::makeExampleOWE("A")}};
    icde::applicatie::BeheerOWEHandler handler{opleidingen, owes};
    icde::rest::BeheerOWEController controller{handler};
};

Json::Value makeMessage(const std::string& code) {
    Json::Value message;
    message["programmeName"] = "HBO-ICT";
    message["code"] = code;
    message["name"] = "Name";
    message["credits"] = studiepunten;
    message["numberOfWeeks"] = aantalWeken;
    message["outcomeUnitName"] = "EVL";
    message["outcomeUnitCredits"] = studiepunten;
    return message;
}

} // namespace

TEST_F(BeheerOWEControllerTest, GivesAnOWEInTheFormOfTheContract) {
    const auto json = controller.getOWE("A");

    EXPECT_EQ(json["code"].asString(), "A");
    EXPECT_EQ(json["numberOfWeeks"].asInt(), 8);
    EXPECT_EQ(json["outcomeUnits"][0]["name"].asString(), "Software Design");
    EXPECT_EQ(json["learningOutcomes"][0]["number"].asInt(), 1);
    EXPECT_EQ(json["learningOutcomes"][0]["outcomeUnitName"].asString(), "Software Design");
    EXPECT_FALSE(json["learningOutcomes"][0]["reused"].asBool());
    EXPECT_TRUE(json["learningOutcomes"][0]["shared"].asBool());
    const auto criterion = json["dimensions"][0]["criteria"][0];
    EXPECT_EQ(criterion["minimumScore"].asInt(), 4);
    EXPECT_EQ(criterion["levels"][0]["score"].asInt(), 10);
    EXPECT_EQ(criterion["learningOutcomeNumbers"][0].asInt(), 1);
    EXPECT_EQ(json["lessons"][0]["criterionCodes"][0].asString(), "C1");
    EXPECT_EQ(json["assessments"][0]["kind"].asString(), "ASSIGNMENT");
    EXPECT_EQ(json["assessments"][0]["deadlineWeek"].asInt(), 5);
}

TEST_F(BeheerOWEControllerTest, MarksAReusedPartAndGivesEmptyLists) {
    const auto owe = icde::tests::makeEmptyOWE("B");
    icde::tests::FakeOWERepository other{{owe}};
    icde::applicatie::BeheerOWEHandler otherHandler{opleidingen, other};
    const icde::rest::BeheerOWEController otherController{otherHandler};
    EXPECT_TRUE(otherController.getOWE("B")["lessons"].isArray());

    const auto les = owes.zoekGedeeldOnderdeel("A-LES");
    les->hergebruikIn(*owe);

    EXPECT_TRUE(otherController.getOWE("B")["lessons"][0]["reused"].asBool());
}

TEST_F(BeheerOWEControllerTest, ListsTheOWEsOfAnOpleiding) {
    const auto json = controller.listOWEs("HBO-ICT");

    ASSERT_EQ(json.size(), 1);
    EXPECT_EQ(json[0]["credits"].asInt(), 15);
}

TEST_F(BeheerOWEControllerTest, TranslatesTheNameOfTheField) {
    Json::Value message;
    message["field"] = "numberOfWeeks";
    message["oldValue"] = "8";
    message["newValue"] = "9";

    controller.changeOWE("A", message);

    EXPECT_EQ(owes.changes(), std::vector<std::string>{"A-ID OWE.aantalWeken 8 9"});
    message["field"] = "code";
    EXPECT_THROW(controller.changeOWE("A", message), icde::domein::OngeldigeInvoerException);
}

TEST_F(BeheerOWEControllerTest, MakesAnOWEFromTheMessage) {
    controller.maakOWE(makeMessage("NEW"));

    EXPECT_EQ(owes.stored(), std::vector<std::string>{"NEW"});
    EXPECT_THROW(controller.maakOWE(makeMessage("A/B")), icde::domein::OngeldigeInvoerException);
}

TEST_F(BeheerOWEControllerTest, ReportsAConflict) {
    Json::Value message;
    message["field"] = "name";
    message["oldValue"] = "Old";
    message["newValue"] = "New";
    owes.makeWijzigVeldFail();

    EXPECT_THROW(controller.changeOWE("A", message), icde::rest::ConflictException);
}

TEST(GenereerDocumentControllerTest, ChoosesTheFileTypeFromTheAcceptHeader) {
    using icde::domein::Bestandstype;
    EXPECT_EQ(icde::rest::chooseBestandstype("*/*"), Bestandstype::PDF);
    EXPECT_EQ(icde::rest::chooseBestandstype(icde::rest::contentType(Bestandstype::WORD)),
              Bestandstype::WORD);
}
