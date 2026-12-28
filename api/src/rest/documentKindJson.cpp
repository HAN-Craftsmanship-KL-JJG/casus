// Pattern: Data Transfer Object, made from the Domain Model.

#include "documentKindJson.hpp"

#include <json/value.h>

#include "DocumentKind.hpp"
#include "answer.hpp"

namespace icde::rest {

Json::Value makeDocumentKind(domain::DocumentKind kind) {
    // A switch, because the compiler warns when a new kind has no name.
    switch (kind) {
    case domain::DocumentKind::COURSE_UNIT_DESCRIPTION:
        return "COURSE_UNIT_DESCRIPTION";
    case domain::DocumentKind::OUTCOME_UNIT_DESCRIPTION:
        return "OUTCOME_UNIT_DESCRIPTION";
    case domain::DocumentKind::ASSESSMENT_PLAN:
        return "ASSESSMENT_PLAN";
    case domain::DocumentKind::ASSESSMENT_FORM:
        return "ASSESSMENT_FORM";
    }
    return "";
}

domain::DocumentKind readDocumentKind(const Json::Value& message) {
    const Json::Value name = readText(message, "documentKind");
    // Searches with makeDocumentKind, so each name is in this file only once.
    for (const auto kind : {
             domain::DocumentKind::COURSE_UNIT_DESCRIPTION,
             domain::DocumentKind::OUTCOME_UNIT_DESCRIPTION,
             domain::DocumentKind::ASSESSMENT_PLAN,
             domain::DocumentKind::ASSESSMENT_FORM,
         }) {
        if (makeDocumentKind(kind) == name) {
            return kind;
        }
    }
    throw BadMessageException{
        "The field documentKind has no kind of document."
    };
}

} // namespace icde::rest
