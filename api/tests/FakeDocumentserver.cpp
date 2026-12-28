// Pattern: Service Stub, for the documentserver.

#include "FakeDocumentserver.hpp"

#include <drogon/HttpAppFramework.h>
#include <drogon/HttpRequest.h>
#include <drogon/HttpResponse.h>
#include <drogon/HttpTypes.h>

#include <cstdint>
#include <functional>
#include <future>
#include <string>
#include <thread>
#include <utility>

namespace icde::tests {

namespace {

constexpr std::uint16_t port = 8081;

} // namespace

void FakeDocumentserver::start() {
    static const FakeDocumentserver server;
}

FakeDocumentserver::FakeDocumentserver() {
    drogon::app().registerHandler(
        "/convert/{fileType}",
        [](const drogon::HttpRequestPtr& request,
           std::function<void(const drogon::HttpResponsePtr&)>&& callback,
           const std::string& /*fileType*/) {
            const auto respond = std::move(callback);
            const auto response = drogon::HttpResponse::newHttpResponse();
            response->setBody(
                request->path() + "\n" + std::string{request->getBody()}
            );
            respond(response);
        },
        {drogon::Post}
    );
    drogon::app().setUploadPath("/tmp/uploads");
    drogon::app().addListener("127.0.0.1", port);

    // Waits until the server runs, so the first test can use it.
    std::promise<void> started;
    drogon::app().getLoop()->queueInLoop([&started] { started.set_value(); });
    thread_ = std::thread{[] { drogon::app().run(); }};
    started.get_future().wait();
}

FakeDocumentserver::~FakeDocumentserver() {
    drogon::app().getLoop()->queueInLoop([] { drogon::app().quit(); });
    thread_.join();
}

} // namespace icde::tests
