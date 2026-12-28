#include "routes.hpp"

#include <drogon/HttpAppFramework.h>
#include <drogon/HttpRequest.h>
#include <drogon/HttpResponse.h>
#include <drogon/HttpTypes.h>
#include <json/value.h>

#include <functional>
#include <string>
#include <utility>

#include "ViewCoverageController.hpp"
#include "answer.hpp"
#include "status.hpp"
#include "user.hpp"

namespace icde::rest {

namespace {

using Request = drogon::HttpRequestPtr;
using Callback = std::function<void(const drogon::HttpResponsePtr&)>;

constexpr int succeeded = 200;
constexpr int notLoggedIn = 401;

// An Answer as a response of Drogon.
drogon::HttpResponsePtr makeResponse(const Answer& answer) {
    auto response =
        answer.body.isNull()
            ? drogon::HttpResponse::newHttpResponse()
            : drogon::HttpResponse::newHttpJsonResponse(answer.body);
    response->setStatusCode(static_cast<drogon::HttpStatusCode>(answer.status));
    return response;
}

// Answers with the JSON of the action.
void answerJson(
    Callback&& callback,
    const std::function<Json::Value()>& action
) {
    const Callback respond = std::move(callback);
    respond(makeResponse(run(succeeded, action)));
}

// Tells Drogon which action answers the method and the path.
// Drogon gives the action the text at each {name} of the
// path, in the same order.
template <typename Action>
void addRoute(
    drogon::HttpMethod method,
    const std::string& path,
    Action&& action
) {
    drogon::app().registerHandler(path, std::forward<Action>(action), {method});
}

void status(const Request& /*request*/, Callback&& callback) {
    answerJson(std::move(callback), &makeStatus);
}

// The user that the proxy has logged in, from its headers. See docs/login.md.
void user(const Request& request, Callback&& callback) {
    const LoggedInUser user{
        .id = request->getHeader("X-Auth-Request-User"),
        .email = request->getHeader("X-Auth-Request-Email"),
        .name = request->getHeader("X-Auth-Request-Preferred-Username"),
        .groups = request->getHeader("X-Auth-Request-Groups"),
    };
    // No header: the request did not pass the login.
    if (user.id.empty()) {
        const Callback respond = std::move(callback);
        respond(makeResponse({.status = notLoggedIn, .body = {}}));
        return;
    }
    answerJson(std::move(callback), [&user] { return makeUser(user); });
}

} // namespace

void registerGeneralRoutes() {
    addRoute(drogon::Get, "/api/status", &status);
    addRoute(drogon::Get, "/api/user", &user);
}

void registerRoutes(const ViewCoverageController& controller) {
    addRoute(
        drogon::Get,
        "/api/programmes",
        [&controller](const Request& /*request*/, Callback&& callback) {
            answerJson(std::move(callback), [&] {
                return controller.getProgrammes();
            });
        }
    );
}

} // namespace icde::rest
