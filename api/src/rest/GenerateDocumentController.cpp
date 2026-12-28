// Pattern: Remote Facade, the endpoints of UC06.

#include "GenerateDocumentController.hpp"

#include <json/value.h>

#include <cstddef>
#include <string>
#include <string_view>
#include <vector>

#include "DocumentKind.hpp"
#include "DocumentTemplate.hpp"
#include "FileType.hpp"
#include "GenerateDocumentHandler.hpp"
#include "answer.hpp"

namespace icde::rest {

namespace {

constexpr const char* wordType =
    "application/vnd.openxmlformats-officedocument.wordprocessingml.document";

std::string_view makeDocumentKind(domain::DocumentKind kind) {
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

// The chosen parts of the document. The list is empty when the
// user wants all parts.
std::vector<std::string> readParts(const Json::Value& message) {
    const Json::Value& list = message["parts"];
    if (!list.isArray()) {
        throw BadMessageException{"The field parts is not a list."};
    }
    std::vector<std::string> parts;
    for (const auto& part : list) {
        if (!part.isString()) {
            throw BadMessageException{"A part is not a text."};
        }
        parts.push_back(part.asString());
    }
    return parts;
}

} // namespace

GenerateDocumentController::GenerateDocumentController(
    application::GenerateDocumentHandler& handler
)
    : handler_(&handler) {}

Json::Value GenerateDocumentController::getTemplates() const {
    Json::Value documentTemplates{Json::arrayValue};
    for (const domain::DocumentTemplatePtr& documentTemplate :
         handler_->getTemplates()) {
        Json::Value item;
        item["name"] = documentTemplate->name();
        item["documentKind"] =
            std::string{makeDocumentKind(documentTemplate->documentKind())};
        item["parts"] = Json::Value{Json::arrayValue};
        for (const auto& part : documentTemplate->parts()) {
            item["parts"].append(part);
        }
        item["layout"] = documentTemplate->layout();
        documentTemplates.append(item);
    }
    return documentTemplates;
}

std::string GenerateDocumentController::generate(
    const std::string& code,
    const Json::Value& message,
    domain::FileType fileType
) {
    const auto templateName = readText(message, "templateName");
    const auto parts = readParts(message);
    std::string file;
    for (const std::byte value :
         handler_->generate(code, templateName, parts, fileType)) {
        file += static_cast<char>(value);
    }
    return file;
}

domain::FileType chooseFileType(const std::string& accept) {
    return accept.find(wordType) == std::string::npos ? domain::FileType::PDF
                                                      : domain::FileType::WORD;
}

std::string contentType(domain::FileType fileType) {
    return fileType == domain::FileType::PDF ? "application/pdf" : wordType;
}

} // namespace icde::rest
