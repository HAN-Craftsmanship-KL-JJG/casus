#include "courseUnitJson.hpp"

#include <json/value.h>

#include <algorithm>
#include <memory>
#include <string>
#include <vector>

#include "Beoordelingscriterium.hpp"
#include "Beoordelingsdimensie.hpp"
#include "EVL.hpp"
#include "Kopieerbaar.hpp"
#include "Leeruitkomst.hpp"
#include "Les.hpp"
#include "Niveau.hpp"
#include "OWE.hpp"
#include "OWEOnderdeel.hpp"
#include "Planning.hpp"
#include "Rubric.hpp"
#include "SoortToetsmoment.hpp"
#include "Toetsmoment.hpp"

namespace icde::rest {

namespace {

using Criteria = std::vector<std::shared_ptr<domein::Beoordelingscriterium>>;

// The fields that every part has.
Json::Value makePart(const domein::OWE& owe, const domein::OWEOnderdeel& onderdeel) {
    Json::Value json;
    json["id"] = onderdeel.id();
    json["shared"] = onderdeel.isShared();
    json["reused"] =
        std::ranges::any_of(owe.listReusedOnderdelen(), [&onderdeel](const auto& reused) {
            return reused->isSameAs(onderdeel);
        });
    return json;
}

// The naam of the EVL with this leeruitkomst.
// Empty for a reused leeruitkomst, because its EVL is in another OWE.
std::string findEVLNaam(const domein::OWE& owe, const domein::Leeruitkomst& leeruitkomst) {
    for (const std::shared_ptr<domein::EVL>& evl : owe.evls()) {
        if (std::ranges::any_of(evl->leeruitkomsten(), [&leeruitkomst](const auto& own) {
                return own->isSameAs(leeruitkomst);
            })) {
            return evl->naam();
        }
    }
    return "";
}

Json::Value makeCriterion(const domein::Beoordelingscriterium& criterium) {
    Json::Value json;
    json["code"] = criterium.code();
    json["name"] = criterium.naam();
    json["weight"] = criterium.weging();
    json["minimumScore"] = criterium.minimumscore();
    json["explanation"] = criterium.uitleg();
    json["levels"] = Json::Value{Json::arrayValue};
    for (const std::shared_ptr<domein::Niveau>& niveau : criterium.niveaus()) {
        Json::Value level;
        level["score"] = niveau->score();
        level["description"] = niveau->beschrijving();
        json["levels"].append(level);
    }
    json["learningOutcomeNumbers"] = Json::Value{Json::arrayValue};
    for (const auto& leeruitkomst : criterium.leeruitkomsten()) {
        json["learningOutcomeNumbers"].append(leeruitkomst->nummer());
    }
    return json;
}

Json::Value makeCriterionCodes(const Criteria& criteria) {
    Json::Value codes{Json::arrayValue};
    for (const auto& criterium : criteria) {
        codes.append(criterium->code());
    }
    return codes;
}

} // namespace

Json::Value makeCourseUnitSummary(const domein::OWE& owe) {
    Json::Value json;
    json["code"] = owe.code();
    json["name"] = owe.naam();
    json["credits"] = owe.studiepunten();
    json["numberOfWeeks"] = owe.planning().aantalWeken();
    return json;
}

Json::Value makeCourseUnit(const domein::OWE& owe) {
    Json::Value json = makeCourseUnitSummary(owe);
    // An empty list must be [] and not null, so each list starts as an array.
    for (const auto* const list :
         {"outcomeUnits", "learningOutcomes", "dimensions", "lessons", "assessments"}) {
        json[list] = Json::Value{Json::arrayValue};
    }
    for (const std::shared_ptr<domein::EVL>& evl : owe.evls()) {
        Json::Value item;
        item["name"] = evl->naam();
        item["credits"] = evl->studiepunten();
        json["outcomeUnits"].append(item);
    }
    for (const auto& leeruitkomst : owe.geefLeeruitkomsten()) {
        Json::Value item = makePart(owe, *leeruitkomst);
        item["number"] = leeruitkomst->nummer();
        item["description"] = leeruitkomst->omschrijving();
        item["outcomeUnitName"] = findEVLNaam(owe, *leeruitkomst);
        json["learningOutcomes"].append(item);
    }
    for (const std::shared_ptr<domein::Beoordelingsdimensie>& dimensie :
         owe.rubric().listDimensies()) {
        Json::Value item = makePart(owe, *dimensie);
        item["name"] = dimensie->naam();
        item["criteria"] = Json::Value{Json::arrayValue};
        for (const auto& criterium : dimensie->criteria()) {
            item["criteria"].append(makeCriterion(*criterium));
        }
        json["dimensions"].append(item);
    }
    for (const std::shared_ptr<domein::Les>& les : owe.planning().geefLessen()) {
        Json::Value item = makePart(owe, *les);
        item["name"] = les->naam();
        item["week"] = les->onderwijsweek();
        item["description"] = les->beschrijving();
        item["criterionCodes"] = makeCriterionCodes(les->criteria());
        json["lessons"].append(item);
    }
    for (const std::shared_ptr<domein::Toetsmoment>& toetsmoment :
         owe.planning().geefToetsmomenten()) {
        Json::Value item = makePart(owe, *toetsmoment);
        item["name"] = toetsmoment->naam();
        item["kind"] = toetsmoment->soortToetsmoment() == domein::SoortToetsmoment::TOETS
                           ? "TEST"
                           : "ASSIGNMENT";
        item["startWeek"] = toetsmoment->startweek();
        item["deadlineWeek"] = toetsmoment->deadlineweek();
        item["criterionCodes"] = makeCriterionCodes(toetsmoment->criteria());
        json["assessments"].append(item);
    }
    return json;
}

Json::Value makeSharedPart(const domein::OWEOnderdeel& onderdeel) {
    Json::Value json;
    json["id"] = onderdeel.id();
    json["kind"] = onderdeel.kind();
    json["name"] = onderdeel.title();
    // The user interface shows the button for a copy only when this is true.
    json["copyable"] = dynamic_cast<const domein::Kopieerbaar*>(&onderdeel) != nullptr;
    return json;
}

} // namespace icde::rest
