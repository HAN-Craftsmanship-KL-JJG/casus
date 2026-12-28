// Pattern: Gateway, for the REST API.

#include "ApiClient.hpp"

#include <drogon/HttpClient.h>
#include <drogon/HttpRequest.h>
#include <drogon/HttpTypes.h>
#include <json/value.h>

#include <stdexcept>
#include <string>
#include <utility>

namespace icde::tests {

namespace {

constexpr double timeoutSeconds = 10.0;

} // namespace

// NOLINTNEXTLINE(bugprone-easily-swappable-parameters): an address is no group
ApiClient::ApiClient(const std::string& url, std::string groups)
    : groups_(std::move(groups)) {
    thread_.run();
    client_ = drogon::HttpClient::newHttpClient(url, thread_.getLoop());
}

ApiAnswer ApiClient::get(const std::string& path) const {
    return send(drogon::Get, path, "");
}

ApiAnswer ApiClient::put(const std::string& path) const {
    return send(drogon::Put, path, "");
}

ApiAnswer ApiClient::remove(const std::string& path) const {
    return send(drogon::Delete, path, "");
}

ApiAnswer ApiClient::post(
    const std::string& path,
    const std::string& message
) const {
    return send(drogon::Post, path, message);
}

ApiAnswer ApiClient::patch(
    const std::string& path,
    const std::string& message
) const {
    return send(drogon::Patch, path, message);
}

// The order is that of HTTP: method, path, message.
ApiAnswer ApiClient::send(
    drogon::HttpMethod method,
    // NOLINTNEXTLINE(bugprone-easily-swappable-parameters)
    const std::string& path,
    const std::string& message
) const {
    const auto request = drogon::HttpRequest::newHttpRequest();
    request->setMethod(method);
    request->setPath(path);
    request->addHeader("X-Auth-Request-User", "test");
    request->addHeader("X-Auth-Request-Preferred-Username", "test");
    request->addHeader("X-Auth-Request-Groups", groups_);
    // The browser sends this header, and the web server asks for it.
    request->addHeader("Sec-Fetch-Site", "same-origin");
    if (!message.empty()) {
        request->setContentTypeCode(drogon::CT_APPLICATION_JSON);
        request->setBody(message);
    }

    const auto [result, response] =
        client_->sendRequest(request, timeoutSeconds);
    if (result != drogon::ReqResult::Ok) {
        throw std::runtime_error{"The API gives no answer. Does it run?"};
    }
    const auto& json = response->getJsonObject();
    return {
        .status = response->getStatusCode(),
        .contentType = response->getHeader("Content-Type"),
        .text = std::string{response->getBody()},
        .json = json ? *json : Json::Value{},
    };
}

} // namespace icde::tests
