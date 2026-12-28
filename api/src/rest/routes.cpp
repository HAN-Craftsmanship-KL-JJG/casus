// Pattern: Remote Facade, the path of every endpoint.

#include "routes.hpp"

#include <drogon/HttpAppFramework.h>
#include <drogon/HttpRequest.h>
#include <drogon/HttpResponse.h>
#include <drogon/HttpTypes.h>
#include <json/value.h>

#include <functional>
#include <string>
#include <utility>

#include "CheckConsistencyController.hpp"
#include "GenerateDocumentController.hpp"
#include "ManageCourseUnitController.hpp"
#include "ManageDocumentTemplateController.hpp"
#include "ManagePlanningController.hpp"
#include "ManageRubricController.hpp"
#include "ReusePartController.hpp"
#include "SharePartController.hpp"
#include "ViewCoverageController.hpp"
#include "answer.hpp"
#include "status.hpp"
#include "user.hpp"

namespace icde::rest {

namespace {

using Request = drogon::HttpRequestPtr;
using Callback = std::function<void(const drogon::HttpResponsePtr&)>;

constexpr int succeeded = 200;
constexpr int created = 201;
constexpr int deleted = 204;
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
    const std::function<Json::Value()>& action,
    int status = succeeded
) {
    const Callback respond = std::move(callback);
    respond(makeResponse(run(status, action)));
}

// Runs an action that changes something, and answers without JSON.
void change(
    Callback&& callback,
    int status,
    const std::function<void()>& action
) {
    const Callback respond = std::move(callback);
    respond(makeResponse(run(status, [&action] {
        action();
        return Json::Value{};
    })));
}

// The JSON of the request. Throws when it is no valid JSON.
const Json::Value& readMessage(const Request& request) {
    const auto& message = request->getJsonObject();
    if (!message) {
        throw BadMessageException{"The message is not valid JSON."};
    }
    return *message;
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

// The routes of UC02, apart from those of UC01 to keep each function short.
void registerLearningOutcomeRoutes(ManageCourseUnitController& controller) {
    addRoute(
        drogon::Post,
        "/api/course-units/{code}/learning-outcomes",
        [&controller](
            const Request& request,
            Callback&& callback,
            const std::string& code
        ) {
            change(std::move(callback), created, [&] {
                controller.addLearningOutcome(code, readMessage(request));
            });
        }
    );

    addRoute(
        drogon::Patch,
        "/api/course-units/{code}/learning-outcomes/{partId}",
        [&controller](
            const Request& request,
            Callback&& callback,
            const std::string& code,
            const std::string& partId
        ) {
            change(std::move(callback), succeeded, [&] {
                controller
                    .changeLearningOutcome(code, partId, readMessage(request));
            });
        }
    );

    addRoute(
        drogon::Delete,
        "/api/course-units/{code}/parts/{partId}",
        [&controller](
            const Request& /*request*/,
            Callback&& callback,
            const std::string& code,
            const std::string& partId
        ) {
            change(std::move(callback), deleted, [&] {
                controller.removePart(code, partId);
            });
        }
    );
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

    addRoute(
        drogon::Get,
        "/api/programmes/{programmeName}/coverage",
        [&controller](
            const Request& /*request*/,
            Callback&& callback,
            const std::string& programmeName
        ) {
            answerJson(std::move(callback), [&] {
                return controller.getCoverage(programmeName);
            });
        }
    );
}

void registerRoutes(ManageCourseUnitController& controller) {
    addRoute(
        drogon::Get,
        "/api/programmes/{programmeName}/course-units",
        [&controller](
            const Request& /*request*/,
            Callback&& callback,
            const std::string& programmeName
        ) {
            answerJson(std::move(callback), [&] {
                return controller.listCourseUnits(programmeName);
            });
        }
    );

    addRoute(
        drogon::Post,
        "/api/course-units",
        [&controller](const Request& request, Callback&& callback) {
            change(std::move(callback), created, [&] {
                controller.createCourseUnit(readMessage(request));
            });
        }
    );

    addRoute(
        drogon::Get,
        "/api/course-units/{code}",
        [&controller](
            const Request& /*request*/,
            Callback&& callback,
            const std::string& code
        ) {
            answerJson(std::move(callback), [&] {
                return controller.getCourseUnit(code);
            });
        }
    );

    addRoute(
        drogon::Patch,
        "/api/course-units/{code}",
        [&controller](
            const Request& request,
            Callback&& callback,
            const std::string& code
        ) {
            change(std::move(callback), succeeded, [&] {
                controller.changeCourseUnit(code, readMessage(request));
            });
        }
    );

    addRoute(
        drogon::Delete,
        "/api/course-units/{code}",
        [&controller](
            const Request& /*request*/,
            Callback&& callback,
            const std::string& code
        ) {
            change(std::move(callback), deleted, [&] {
                controller.removeCourseUnit(code);
            });
        }
    );

    addRoute(
        drogon::Post,
        "/api/course-units/{code}/outcome-units",
        [&controller](
            const Request& request,
            Callback&& callback,
            const std::string& code
        ) {
            change(std::move(callback), created, [&] {
                controller.addOutcomeUnit(code, readMessage(request));
            });
        }
    );

    addRoute(
        drogon::Delete,
        "/api/course-units/{code}/outcome-units/{outcomeUnitName}",
        [&controller](
            const Request& /*request*/,
            Callback&& callback,
            const std::string& code,
            const std::string& outcomeUnitName
        ) {
            change(std::move(callback), deleted, [&] {
                controller.removeOutcomeUnit(code, outcomeUnitName);
            });
        }
    );

    registerLearningOutcomeRoutes(controller);
}

void registerRoutes(ManageRubricController& controller) {
    addRoute(
        drogon::Post,
        "/api/course-units/{code}/dimensions",
        [&controller](
            const Request& request,
            Callback&& callback,
            const std::string& code
        ) {
            change(std::move(callback), created, [&] {
                controller.addDimension(code, readMessage(request));
            });
        }
    );

    addRoute(
        drogon::Post,
        "/api/course-units/{code}/dimensions/{dimensionName}/criteria",
        [&controller](
            const Request& request,
            Callback&& callback,
            const std::string& code,
            const std::string& dimensionName
        ) {
            change(std::move(callback), created, [&] {
                controller
                    .addCriterion(code, dimensionName, readMessage(request));
            });
        }
    );

    // Two routes with the same path, each for its own method.
    const std::string criterionPath =
        "/api/course-units/{code}/dimensions/{dimensionName}"
        "/criteria/{criterionCode}";
    addRoute(
        drogon::Patch,
        criterionPath,
        [&controller](
            const Request& request,
            Callback&& callback,
            const std::string& code,
            const std::string& dimensionName,
            const std::string& criterionCode
        ) {
            change(std::move(callback), succeeded, [&] {
                controller.changeCriterion(
                    code,
                    dimensionName,
                    criterionCode,
                    readMessage(request)
                );
            });
        }
    );
    addRoute(
        drogon::Delete,
        criterionPath,
        [&controller](
            const Request& /*request*/,
            Callback&& callback,
            const std::string& code,
            const std::string& dimensionName,
            const std::string& criterionCode
        ) {
            change(std::move(callback), deleted, [&] {
                controller.removeCriterion(code, dimensionName, criterionCode);
            });
        }
    );
}

void registerRoutes(ManagePlanningController& controller) {
    addRoute(
        drogon::Get,
        "/api/course-units/{code}/criteria",
        [&controller](
            const Request& /*request*/,
            Callback&& callback,
            const std::string& code
        ) {
            answerJson(std::move(callback), [&] {
                return controller.getCriteria(code);
            });
        }
    );

    addRoute(
        drogon::Post,
        "/api/course-units/{code}/lessons",
        [&controller](
            const Request& request,
            Callback&& callback,
            const std::string& code
        ) {
            answerJson(
                std::move(callback),
                [&] {
                    return controller.addLesson(code, readMessage(request));
                },
                created
            );
        }
    );

    addRoute(
        drogon::Patch,
        "/api/course-units/{code}/lessons/{partId}",
        [&controller](
            const Request& request,
            Callback&& callback,
            const std::string& code,
            const std::string& partId
        ) {
            answerJson(std::move(callback), [&] {
                return controller
                    .changeLesson(code, partId, readMessage(request));
            });
        }
    );

    addRoute(
        drogon::Post,
        "/api/course-units/{code}/assessments",
        [&controller](
            const Request& request,
            Callback&& callback,
            const std::string& code
        ) {
            answerJson(
                std::move(callback),
                [&] {
                    return controller.addAssessment(code, readMessage(request));
                },
                created
            );
        }
    );

    addRoute(
        drogon::Patch,
        "/api/course-units/{code}/assessments/{partId}",
        [&controller](
            const Request& request,
            Callback&& callback,
            const std::string& code,
            const std::string& partId
        ) {
            answerJson(std::move(callback), [&] {
                return controller
                    .changeAssessment(code, partId, readMessage(request));
            });
        }
    );
}

void registerRoutes(const CheckConsistencyController& controller) {
    addRoute(
        drogon::Get,
        "/api/course-units/{code}/violations",
        [&controller](
            const Request& /*request*/,
            Callback&& callback,
            const std::string& code
        ) {
            answerJson(std::move(callback), [&] {
                return controller.check(code);
            });
        }
    );
}

void registerRoutes(SharePartController& controller) {
    // PUT, because doing it twice gives the same result as doing it once.
    addRoute(
        drogon::Put,
        "/api/course-units/{code}/parts/{partId}/shared",
        [&controller](
            const Request& /*request*/,
            Callback&& callback,
            const std::string& code,
            const std::string& partId
        ) {
            change(std::move(callback), succeeded, [&] {
                controller.share(code, partId);
            });
        }
    );
}

void registerRoutes(ReusePartController& controller) {
    addRoute(
        drogon::Get,
        "/api/course-units/{code}/shared-parts",
        [&controller](
            const Request& /*request*/,
            Callback&& callback,
            const std::string& code
        ) {
            answerJson(std::move(callback), [&] {
                return controller.getSharedParts(code);
            });
        }
    );

    // PUT for a reference: doing it twice gives the same result as doing
    // it once.
    addRoute(
        drogon::Put,
        "/api/course-units/{code}/reused-parts/{partId}",
        [&controller](
            const Request& /*request*/,
            Callback&& callback,
            const std::string& code,
            const std::string& partId
        ) {
            change(std::move(callback), succeeded, [&] {
                controller.reusePart(code, partId);
            });
        }
    );

    // POST for a copy: each call makes another one.
    addRoute(
        drogon::Post,
        "/api/course-units/{code}/copies",
        [&controller](
            const Request& request,
            Callback&& callback,
            const std::string& code
        ) {
            change(std::move(callback), created, [&] {
                controller.copyPart(code, readMessage(request));
            });
        }
    );
}

void registerRoutes(GenerateDocumentController& controller) {
    addRoute(
        drogon::Get,
        "/api/document-templates",
        [&controller](const Request& /*request*/, Callback&& callback) {
            answerJson(std::move(callback), [&] {
                return controller.getTemplates();
            });
        }
    );

    addRoute(
        drogon::Post,
        "/api/course-units/{code}/documents",
        [&controller](
            const Request& request,
            Callback&& callback,
            const std::string& code
        ) {
            const Callback respond = std::move(callback);
            const auto fileType = chooseFileType(request->getHeader("Accept"));
            std::string file;
            const auto answer = run(created, [&] {
                file =
                    controller.generate(code, readMessage(request), fileType);
                return Json::Value{};
            });
            const auto response = makeResponse(answer);
            if (answer.status == created) {
                response->setContentTypeString(contentType(fileType));
                response->setBody(std::move(file));
            }
            respond(response);
        }
    );
}

void registerRoutes(ManageDocumentTemplateController& controller) {
    addRoute(
        drogon::Post,
        "/api/document-templates",
        [&controller](const Request& request, Callback&& callback) {
            change(std::move(callback), created, [&] {
                controller.addTemplate(readMessage(request));
            });
        }
    );

    addRoute(
        drogon::Patch,
        "/api/document-templates/{templateName}",
        [&controller](
            const Request& request,
            Callback&& callback,
            const std::string& templateName
        ) {
            change(std::move(callback), succeeded, [&] {
                controller.changeTemplate(templateName, readMessage(request));
            });
        }
    );
}

} // namespace icde::rest
