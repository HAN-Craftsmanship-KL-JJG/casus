#include <drogon/HttpAppFramework.h>
#include <drogon/HttpRequest.h>
#include <drogon/HttpResponse.h>
#include <drogon/HttpTypes.h>
#include <drogon/orm/DbClient.h>

#include <cstdint>
#include <exception>
#include <functional>
#include <iostream>
#include <utility>

#include "OpvragenDekkingController.hpp"
#include "OpvragenDekkingHandler.hpp"
#include "PostgresOpleidingRepository.hpp"
#include "status.hpp"

namespace {

using Callback = std::function<void(const drogon::HttpResponsePtr&)>;

constexpr std::uint16_t port = 8080;

void status(const drogon::HttpRequestPtr& /*request*/, Callback&& callback) {
    // Drogon hands the callback over, so this function takes it over.
    const Callback respond = std::move(callback);
    respond(drogon::HttpResponse::newHttpJsonResponse(icde::rest::makeStatus()));
}

} // namespace

// The only file that knows both rest and datalaag.
// It creates the repositories, hands them to the handlers, and registers the routes.
int main() {
    // An exception that leaves main ends the program without a message, so log it here.
    try {
        // An empty connection string makes libpq read PGHOST, PGDATABASE, PGUSER and PGPASSWORD.
        // The client has its own thread, so a handler may wait for it (design choice A3).
        const drogon::orm::DbClientPtr database = drogon::orm::DbClient::newPgClient("", 1);

        icde::datalaag::PostgresOpleidingRepository opleidingen{database};
        const icde::applicatie::OpvragenDekkingHandler opvragenDekking{opleidingen};
        const icde::rest::OpvragenDekkingController opvragenDekkingController{opvragenDekking};

        drogon::app().registerHandler("/api/status", &status, {drogon::Get});

        // When the database fails, Drogon logs the exception and answers 500.
        drogon::app().registerHandler(
            "/api/opleidingen",
            [&opvragenDekkingController](const drogon::HttpRequestPtr& /*request*/,
                                         Callback&& callback) {
                const Callback respond = std::move(callback);
                respond(drogon::HttpResponse::newHttpJsonResponse(
                    opvragenDekkingController.geefOpleidingen()));
            },
            {drogon::Get});

        // Only /tmp is writable in the container.
        drogon::app().setUploadPath("/tmp/uploads");
        drogon::app().addListener("0.0.0.0", port);
        drogon::app().run();
    } catch (const std::exception& fout) {
        std::cerr << "icde-api stops: " << fout.what() << '\n';
        return 1;
    } catch (...) {
        std::cerr << "icde-api stops: unknown exception" << '\n';
        return 1;
    }
    return 0;
}
