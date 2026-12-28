#include "GenereerDocumentHandler.hpp"

#include <gtest/gtest.h>

#include <cstddef>
#include <memory>
#include <string>
#include <vector>

#include "Bestandstype.hpp"
#include "Documentomzetter.hpp"
#include "Documentsjabloon.hpp"
#include "DocumentsjabloonRepository.hpp"
#include "FakeOWERepository.hpp"
#include "NotFoundException.hpp"
#include "OngeldigeInvoerException.hpp"
#include "SoortDocument.hpp"
#include "exampleOWE.hpp"

using icde::applicatie::GenereerDocumentHandler;
using icde::domein::Bestandstype;
using icde::domein::Documentsjabloon;

namespace {

class FakeSjablonen : public icde::domein::DocumentsjabloonRepository {
public:
    [[nodiscard]] std::shared_ptr<Documentsjabloon> zoek(const std::string& naam) const override {
        return naam == sjabloon_->naam() ? sjabloon_ : nullptr;
    }
    [[nodiscard]] std::vector<std::shared_ptr<Documentsjabloon>> zoekAlle() const override {
        return {sjabloon_};
    }
    void bewaar(const Documentsjabloon& /*sjabloon*/) override {}

private:
    std::shared_ptr<Documentsjabloon> sjabloon_ =
        std::make_shared<Documentsjabloon>(icde::domein::SjabloonData{
            .naam = "Lessons",
            .soortDocument = icde::domein::SoortDocument::OWE_BESCHRIJVING,
            .onderdelen = {"lessons"},
            .opmaak = "#set text(size: 11pt)",
        });
};

// Remembers what it gets, so the test needs no documentserver.
class FakeOmzetter : public icde::domein::Documentomzetter {
public:
    [[nodiscard]] std::vector<std::byte> zetOm(const std::string& inhoud, const std::string& opmaak,
                                               Bestandstype bestandstype) const override {
        received_ = inhoud;
        receivedOpmaak_ = opmaak;
        receivedType_ = bestandstype;
        return {std::byte{1}, std::byte{2}};
    }

    [[nodiscard]] const std::string& received() const {
        return received_;
    }
    [[nodiscard]] const std::string& receivedOpmaak() const {
        return receivedOpmaak_;
    }
    [[nodiscard]] Bestandstype receivedType() const {
        return receivedType_;
    }

private:
    // mutable, because zetOm is const in the interface.
    mutable std::string received_;
    mutable std::string receivedOpmaak_;
    mutable Bestandstype receivedType_{};
};

class GenereerDocumentHandlerTest : public testing::Test {
protected:
    icde::tests::FakeOWERepository owes{
        {icde::tests::makeExampleOWE("A"), icde::tests::makeEmptyOWE("B")}};
    FakeSjablonen sjablonen;
    FakeOmzetter omzetter;
    GenereerDocumentHandler handler{owes, sjablonen, omzetter};
};

} // namespace

TEST_F(GenereerDocumentHandlerTest, GivesContentAndLayoutToTheOmzetter) {
    const auto file = handler.genereer("A", "Lessons", {}, Bestandstype::WORD);

    EXPECT_EQ(file.size(), 2);
    EXPECT_NE(omzetter.received().find("UML"), std::string::npos);
    EXPECT_EQ(omzetter.receivedOpmaak(), "#set text(size: 11pt)");
    EXPECT_EQ(omzetter.receivedType(), Bestandstype::WORD);
}

TEST_F(GenereerDocumentHandlerTest, MakesNoDocumentWhenDataIsMissing) {
    EXPECT_THROW((void)handler.genereer("B", "Lessons", {}, Bestandstype::PDF),
                 icde::domein::OngeldigeInvoerException);
    EXPECT_THROW((void)handler.genereer("A", "Unknown", {}, Bestandstype::PDF),
                 icde::domein::NotFoundException);
    EXPECT_TRUE(omzetter.received().empty());
}
