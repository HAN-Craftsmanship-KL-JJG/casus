#include "GenereerDocumentController.hpp"

#include <json/value.h>

#include <cstddef>
#include <memory>
#include <string>
#include <string_view>
#include <vector>

#include "Bestandstype.hpp"
#include "Documentsjabloon.hpp"
#include "GenereerDocumentHandler.hpp"
#include "SoortDocument.hpp"
#include "answer.hpp"

namespace icde::rest {

namespace {

constexpr const char* wordType =
    "application/vnd.openxmlformats-officedocument.wordprocessingml.document";

std::string_view makeDocumentKind(domein::SoortDocument soort) {
    switch (soort) {
    case domein::SoortDocument::OWE_BESCHRIJVING:
        return "COURSE_UNIT_DESCRIPTION";
    case domein::SoortDocument::EVL_BESCHRIJVING:
        return "OUTCOME_UNIT_DESCRIPTION";
    case domein::SoortDocument::TOETSPLANNING:
        return "ASSESSMENT_PLAN";
    case domein::SoortDocument::BEOORDELINGSFORMULIER:
        return "ASSESSMENT_FORM";
    }
    return "";
}

} // namespace

GenereerDocumentController::GenereerDocumentController(applicatie::GenereerDocumentHandler& handler)
    : handler_(&handler) {}

Json::Value GenereerDocumentController::geefSjablonen() const {
    Json::Value sjablonen{Json::arrayValue};
    for (const std::shared_ptr<domein::Documentsjabloon>& sjabloon : handler_->geefSjablonen()) {
        Json::Value item;
        item["name"] = sjabloon->naam();
        item["documentKind"] = std::string{makeDocumentKind(sjabloon->soortDocument())};
        item["parts"] = Json::Value{Json::arrayValue};
        for (const auto& onderdeel : sjabloon->onderdelen()) {
            item["parts"].append(onderdeel);
        }
        item["layout"] = sjabloon->opmaak();
        sjablonen.append(item);
    }
    return sjablonen;
}

std::string GenereerDocumentController::genereer(const std::string& code,
                                                 const Json::Value& message,
                                                 domein::Bestandstype bestandstype) {
    const auto sjabloonNaam = readText(message, "templateName");
    std::vector<std::string> onderdelen;
    const Json::Value& list = message["parts"];
    if (!list.isArray()) {
        throw BadMessageException{"The field parts is not a list."};
    }
    for (const auto& onderdeel : list) {
        if (!onderdeel.isString()) {
            throw BadMessageException{"A part is not a text."};
        }
        onderdelen.push_back(onderdeel.asString());
    }
    std::string file;
    for (const std::byte value : handler_->genereer(code, sjabloonNaam, onderdelen, bestandstype)) {
        file += static_cast<char>(value);
    }
    return file;
}

domein::Bestandstype chooseBestandstype(const std::string& accept) {
    return accept.find(wordType) == std::string::npos ? domein::Bestandstype::PDF
                                                      : domein::Bestandstype::WORD;
}

std::string contentType(domein::Bestandstype bestandstype) {
    return bestandstype == domein::Bestandstype::PDF ? "application/pdf" : wordType;
}

} // namespace icde::rest
