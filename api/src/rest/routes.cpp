#include "routes.hpp"

#include <drogon/HttpAppFramework.h>
#include <drogon/HttpRequest.h>
#include <drogon/HttpResponse.h>
#include <drogon/HttpTypes.h>
#include <json/value.h>

#include <functional>
#include <string>
#include <utility>

#include "BeheerOWEController.hpp"
#include "ControleerConsistentieController.hpp"
#include "GenereerDocumentController.hpp"
#include "ShareAndReuseController.hpp"
#include "answer.hpp"

namespace icde::rest {

namespace {

using Callback = std::function<void(const drogon::HttpResponsePtr&)>;

constexpr int succeeded = 200;
constexpr int created = 201;
constexpr int deleted = 204;

drogon::HttpResponsePtr makeResponse(const Answer& answer) {
    auto response = answer.body.isNull() ? drogon::HttpResponse::newHttpResponse()
                                         : drogon::HttpResponse::newHttpJsonResponse(answer.body);
    response->setStatusCode(static_cast<drogon::HttpStatusCode>(answer.status));
    return response;
}

// Answers with the JSON of the action.
void answerJson(Callback&& callback, const std::function<Json::Value()>& action) {
    const Callback respond = std::move(callback);
    respond(makeResponse(run(succeeded, action)));
}

// Runs an action that changes something, and answers without JSON.
void change(Callback&& callback, int status, const std::function<void()>& action) {
    const Callback respond = std::move(callback);
    respond(makeResponse(run(status, [&action] {
        action();
        return Json::Value{};
    })));
}

// The JSON of the request. Throws when it is no valid JSON.
const Json::Value& readMessage(const drogon::HttpRequestPtr& request) {
    const auto& message = request->getJsonObject();
    if (!message) {
        throw BadMessageException{"The message is not valid JSON."};
    }
    return *message;
}

} // namespace

void registerRoutes(BeheerOWEController& controller) {
    drogon::app().registerHandler(
        "/api/programmes/{programmeName}/course-units",
        [&controller](const drogon::HttpRequestPtr& /*request*/, Callback&& callback,
                      const std::string& programmeName) {
            answerJson(std::move(callback), [&] { return controller.listOWEs(programmeName); });
        },
        {drogon::Get});
    drogon::app().registerHandler(
        "/api/course-units",
        [&controller](const drogon::HttpRequestPtr& request, Callback&& callback) {
            change(std::move(callback), created, [&] { controller.maakOWE(readMessage(request)); });
        },
        {drogon::Post});
    drogon::app().registerHandler("/api/course-units/{code}",
                                  [&controller](const drogon::HttpRequestPtr& /*request*/,
                                                Callback&& callback, const std::string& code) {
                                      answerJson(std::move(callback),
                                                 [&] { return controller.getOWE(code); });
                                  },
                                  {drogon::Get});
    drogon::app().registerHandler("/api/course-units/{code}",
                                  [&controller](const drogon::HttpRequestPtr& request,
                                                Callback&& callback, const std::string& code) {
                                      change(std::move(callback), succeeded, [&] {
                                          controller.changeOWE(code, readMessage(request));
                                      });
                                  },
                                  {drogon::Patch});
    drogon::app().registerHandler("/api/course-units/{code}",
                                  [&controller](const drogon::HttpRequestPtr& /*request*/,
                                                Callback&& callback, const std::string& code) {
                                      change(std::move(callback), deleted,
                                             [&] { controller.verwijderOWE(code); });
                                  },
                                  {drogon::Delete});
    drogon::app().registerHandler("/api/course-units/{code}/outcome-units",
                                  [&controller](const drogon::HttpRequestPtr& request,
                                                Callback&& callback, const std::string& code) {
                                      change(std::move(callback), created, [&] {
                                          controller.toevoegenEVL(code, readMessage(request));
                                      });
                                  },
                                  {drogon::Post});
    drogon::app().registerHandler(
        "/api/course-units/{code}/outcome-units/{outcomeUnitName}",
        [&controller](const drogon::HttpRequestPtr& /*request*/, Callback&& callback,
                      const std::string& code, const std::string& outcomeUnitName) {
            change(std::move(callback), deleted,
                   [&] { controller.verwijderEVL(code, outcomeUnitName); });
        },
        {drogon::Delete});
}

void registerRoutes(const ControleerConsistentieController& controller) {
    drogon::app().registerHandler("/api/course-units/{code}/violations",
                                  [&controller](const drogon::HttpRequestPtr& /*request*/,
                                                Callback&& callback, const std::string& code) {
                                      answerJson(std::move(callback),
                                                 [&] { return controller.controleer(code); });
                                  },
                                  {drogon::Get});
}

void registerRoutes(ShareAndReuseController& controller) {
    // PUT for sharing and for a reference: doing it twice gives the same result as doing it once.
    drogon::app().registerHandler(
        "/api/course-units/{code}/parts/{partId}/shared",
        [&controller](const drogon::HttpRequestPtr& /*request*/, Callback&& callback,
                      const std::string& code, const std::string& partId) {
            change(std::move(callback), succeeded, [&] { controller.deel(code, partId); });
        },
        {drogon::Put});
    drogon::app().registerHandler("/api/course-units/{code}/shared-parts",
                                  [&controller](const drogon::HttpRequestPtr& /*request*/,
                                                Callback&& callback, const std::string& code) {
                                      answerJson(std::move(callback), [&] {
                                          return controller.geefGedeeldeOnderdelen(code);
                                      });
                                  },
                                  {drogon::Get});
    drogon::app().registerHandler("/api/course-units/{code}/reused-parts/{partId}",
                                  [&controller](const drogon::HttpRequestPtr& /*request*/,
                                                Callback&& callback, const std::string& code,
                                                const std::string& partId) {
                                      change(std::move(callback), succeeded,
                                             [&] { controller.opnemenOnderdeel(code, partId); });
                                  },
                                  {drogon::Put});
    // POST for a copy: each call makes another one.
    drogon::app().registerHandler("/api/course-units/{code}/copies",
                                  [&controller](const drogon::HttpRequestPtr& request,
                                                Callback&& callback, const std::string& code) {
                                      change(std::move(callback), created, [&] {
                                          controller.opnemenKopie(code, readMessage(request));
                                      });
                                  },
                                  {drogon::Post});
}

void registerRoutes(GenereerDocumentController& controller) {
    drogon::app().registerHandler(
        "/api/document-templates",
        [&controller](const drogon::HttpRequestPtr& /*request*/, Callback&& callback) {
            answerJson(std::move(callback), [&] { return controller.geefSjablonen(); });
        },
        {drogon::Get});
    drogon::app().registerHandler(
        "/api/course-units/{code}/documents",
        [&controller](const drogon::HttpRequestPtr& request, Callback&& callback,
                      const std::string& code) {
            const Callback respond = std::move(callback);
            const auto bestandstype = chooseBestandstype(request->getHeader("Accept"));
            std::string file;
            const auto answer = run(created, [&] {
                file = controller.genereer(code, readMessage(request), bestandstype);
                return Json::Value{};
            });
            const auto response = makeResponse(answer);
            if (answer.status == created) {
                response->setContentTypeString(contentType(bestandstype));
                response->setBody(std::move(file));
            }
            respond(response);
        },
        {drogon::Post});
}

} // namespace icde::rest
