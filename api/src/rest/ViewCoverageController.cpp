// Pattern: Remote Facade, the endpoints of UC08.

#include "ViewCoverageController.hpp"

#include <json/config.h>
#include <json/value.h>

#include <string>

#include "Coverage.hpp"
#include "LearningOutcome.hpp"
#include "Programme.hpp"
#include "ViewCoverageHandler.hpp"

namespace icde::rest {

namespace {

// Numbers and not the lists, because the overview shows only the numbers.
Json::Value makeCoverage(const domain::Coverage& coverage) {
    const auto& learningOutcome = coverage.learningOutcome();
    Json::Value json;
    json["learningOutcome"]["id"] = learningOutcome.id();
    json["learningOutcome"]["number"] = learningOutcome.number();
    json["learningOutcome"]["description"] = learningOutcome.description();
    json["criterionCount"] = Json::UInt64{coverage.criteria().size()};
    json["assessmentCount"] = Json::UInt64{coverage.assessments().size()};
    json["lessonCount"] = Json::UInt64{coverage.lessons().size()};
    json["complete"] = coverage.isComplete();
    return json;
}

} // namespace

ViewCoverageController::ViewCoverageController(
    const application::ViewCoverageHandler& handler
)
    : handler_(&handler) {}

Json::Value ViewCoverageController::getProgrammes() const {
    Json::Value programmes{Json::arrayValue};
    for (const auto& programme : handler_->getProgrammes()) {
        Json::Value item;
        item["name"] = programme.name();
        programmes.append(item);
    }
    return programmes;
}

Json::Value ViewCoverageController::getCoverage(
    const std::string& programmeName
) const {
    Json::Value coverages{Json::arrayValue};
    for (const auto& coverage : handler_->getCoverage(programmeName)) {
        coverages.append(makeCoverage(coverage));
    }
    return coverages;
}

} // namespace icde::rest
