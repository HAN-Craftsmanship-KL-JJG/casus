// Pattern: Gateway, for the REST API.

#ifndef API_TESTS_APICLIENT_HPP
#define API_TESTS_APICLIENT_HPP

#include <drogon/HttpClient.h>
#include <drogon/HttpTypes.h>
#include <json/value.h>
#include <trantor/net/EventLoopThread.h>

#include <string>

namespace icde::tests {

struct ApiAnswer {
    int status = 0;
    std::string contentType;
    std::string text;
    // Null when the answer is no JSON.
    Json::Value json;
};

// The only class of the tests that knows HTTP, so a test reads as a list of
// calls. It sends the headers that the proxy sets after a login, see
// docs/login.md.
class ApiClient {
public:
    // The groups are those of the user in Pocket ID, separated by commas.
    ApiClient(const std::string& url, std::string groups);

    // The message is JSON text, so a test shows what the browser sends.
    [[nodiscard]] ApiAnswer get(const std::string& path) const;
    [[nodiscard]] ApiAnswer put(const std::string& path) const;
    [[nodiscard]] ApiAnswer remove(const std::string& path) const;
    [[nodiscard]] ApiAnswer post(
        const std::string& path,
        const std::string& message
    ) const;
    [[nodiscard]] ApiAnswer patch(
        const std::string& path,
        const std::string& message
    ) const;

private:
    [[nodiscard]] ApiAnswer send(
        drogon::HttpMethod method,
        const std::string& path,
        const std::string& message
    ) const;

    // The client needs a thread of its own, because send() waits for the
    // answer.
    trantor::EventLoopThread thread_;
    std::string groups_;
    drogon::HttpClientPtr client_;
};

} // namespace icde::tests

#endif // API_TESTS_APICLIENT_HPP
