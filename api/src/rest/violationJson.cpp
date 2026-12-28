// Pattern: Data Transfer Object, made from the Domain Model.

#include "violationJson.hpp"

#include <json/value.h>

#include <vector>

#include "Violation.hpp"

namespace icde::rest {

Json::Value makeViolations(const std::vector<domain::Violation>& violations) {
    // An empty list must be [] and not null.
    Json::Value list{Json::arrayValue};
    for (const auto& violation : violations) {
        Json::Value item;
        item["rule"] = violation.rule();
        item["message"] = violation.message();
        list.append(item);
    }
    return list;
}

} // namespace icde::rest
