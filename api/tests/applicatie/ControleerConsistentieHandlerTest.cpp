#include "ControleerConsistentieHandler.hpp"

#include <gtest/gtest.h>

#include <vector>

#include "Consistentieregel.hpp"
#include "FakeOWERepository.hpp"
#include "NotFoundException.hpp"
#include "OWE.hpp"
#include "OngeldigeInvoerException.hpp"
#include "Overtreding.hpp"
#include "exampleOWE.hpp"

using icde::applicatie::ControleerConsistentieHandler;
using icde::domein::Overtreding;
using icde::tests::FakeOWERepository;

namespace {

// A rule that the handler does not know: it works without a change of the handler (K4).
class AlwaysBrokenRegel : public icde::domein::Consistentieregel {
public:
    [[nodiscard]] std::vector<Overtreding> controleer(const icde::domein::OWE& owe) const override {
        return {Overtreding{"TEST", {}, owe.code()}};
    }
};

} // namespace

TEST(ControleerConsistentieHandlerTest, CollectsTheOvertredingenOfAllRules) {
    FakeOWERepository owes{{icde::tests::makeExampleOWE("A")}};
    const AlwaysBrokenRegel first;
    const AlwaysBrokenRegel second;
    const ControleerConsistentieHandler handler{owes, {&first, &second}};

    const auto overtredingen = handler.controleer("A");

    ASSERT_EQ(overtredingen.size(), 2);
    EXPECT_EQ(overtredingen.at(0).melding(), "A");
}

TEST(ControleerConsistentieHandlerTest, RefusesAnOWEWithoutLeeruitkomsten) {
    FakeOWERepository owes{{icde::tests::makeEmptyOWE("A")}};
    const ControleerConsistentieHandler handler{owes, {}};

    EXPECT_THROW((void)handler.controleer("A"), icde::domein::OngeldigeInvoerException);
    EXPECT_THROW((void)handler.controleer("X"), icde::domein::NotFoundException);
}
