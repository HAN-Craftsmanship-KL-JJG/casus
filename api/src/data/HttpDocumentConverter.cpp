// Pattern: Adapter and Gateway, for the documentserver (A2).

#include "HttpDocumentConverter.hpp"

#include <drogon/HttpClient.h>
#include <drogon/HttpRequest.h>
#include <drogon/HttpTypes.h>

#include <cstddef>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

#include "FileType.hpp"

namespace icde::data {

namespace {

// A stuck documentserver must not keep a thread of the api forever.
constexpr double timeoutSeconds = 30.0;

} // namespace

HttpDocumentConverter::HttpDocumentConverter(std::string url)
    : url_(std::move(url)), loop_(thread_.getLoop()) {
    thread_.run();
}

std::vector<std::byte> HttpDocumentConverter::convert(
    const std::string& content,
    const std::string& layout,
    domain::FileType fileType
) const {
    const auto request = drogon::HttpRequest::newHttpRequest();
    request->setMethod(drogon::Post);
    request->setPath(
        fileType == domain::FileType::PDF ? "/convert/pdf" : "/convert/docx"
    );
    // The layout goes in a raw block: Typst code between the Markdown.
    // Pandoc gives it to Typst for a PDF, and leaves it out of a Word file.
    // So the documentserver needs no second parameter.
    request->setBody("```{=typst}\n" + layout + "\n```\n\n" + content);

    const auto client = drogon::HttpClient::newHttpClient(url_, loop_);
    const auto [result, answer] = client->sendRequest(request, timeoutSeconds);
    if (result != drogon::ReqResult::Ok ||
        answer->getStatusCode() != drogon::k200OK) {
        throw std::runtime_error{
            "The documentserver did not make the document"
        };
    }
    std::vector<std::byte> file;
    file.reserve(answer->getBody().size());
    for (const char character : answer->getBody()) {
        file.push_back(static_cast<std::byte>(character));
    }
    return file;
}

} // namespace icde::data
