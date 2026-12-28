#include "HttpDocumentomzetter.hpp"

#include <drogon/HttpClient.h>
#include <drogon/HttpRequest.h>
#include <drogon/HttpTypes.h>

#include <cstddef>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

#include "Bestandstype.hpp"

namespace icde::datalaag {

namespace {

// A stuck documentserver must not keep a thread of the api forever.
constexpr double timeoutSeconds = 30.0;

} // namespace

HttpDocumentomzetter::HttpDocumentomzetter(std::string url)
    : url_(std::move(url)), loop_(thread_.getLoop()) {
    thread_.run();
}

std::vector<std::byte> HttpDocumentomzetter::zetOm(const std::string& inhoud,
                                                   const std::string& opmaak,
                                                   domein::Bestandstype bestandstype) const {
    const auto request = drogon::HttpRequest::newHttpRequest();
    request->setMethod(drogon::Post);
    request->setPath(bestandstype == domein::Bestandstype::PDF ? "/convert/pdf" : "/convert/docx");
    // A raw block is Typst code between the Markdown. Pandoc passes it on to Typst for a PDF, and
    // leaves it out of a Word file.
    // So the documentserver needs no second parameter.
    request->setBody("```{=typst}\n" + opmaak + "\n```\n\n" + inhoud);

    const auto client = drogon::HttpClient::newHttpClient(url_, loop_);
    const auto [result, answer] = client->sendRequest(request, timeoutSeconds);
    if (result != drogon::ReqResult::Ok || answer->getStatusCode() != drogon::k200OK) {
        throw std::runtime_error{"The documentserver did not make the document"};
    }
    std::vector<std::byte> file;
    file.reserve(answer->getBody().size());
    for (const char character : answer->getBody()) {
        file.push_back(static_cast<std::byte>(character));
    }
    return file;
}

} // namespace icde::datalaag
