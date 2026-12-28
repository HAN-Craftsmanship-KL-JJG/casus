#include <drogon/HttpAppFramework.h>
#include <drogon/HttpRequest.h>
#include <drogon/HttpResponse.h>
#include <drogon/HttpTypes.h>
#include <drogon/orm/DbClient.h>

#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <exception>
#include <functional>
#include <iostream>
#include <string>
#include <utility>

#include "BeheerOWEController.hpp"
#include "BeheerOWEHandler.hpp"
#include "ControleerConsistentieController.hpp"
#include "ControleerConsistentieHandler.hpp"
#include "CriteriumBeoordeeldRegel.hpp"
#include "CriteriumHeeftLesRegel.hpp"
#include "DeelOnderdeelHandler.hpp"
#include "GenereerDocumentController.hpp"
#include "GenereerDocumentHandler.hpp"
#include "HergebruikOnderdeelHandler.hpp"
#include "HttpDocumentomzetter.hpp"
#include "LeeruitkomstGetoetstRegel.hpp"
#include "LesDraagtBijRegel.hpp"
#include "OpvragenDekkingController.hpp"
#include "OpvragenDekkingHandler.hpp"
#include "PostgresDocumentsjabloonRepository.hpp"
#include "PostgresOWERepository.hpp"
#include "PostgresOpleidingRepository.hpp"
#include "ShareAndReuseController.hpp"
#include "ToetsdrukRegel.hpp"
#include "gebruiker.hpp"
#include "routes.hpp"
#include "status.hpp"

namespace {

using Callback = std::function<void(const drogon::HttpResponsePtr&)>;

constexpr std::uint16_t port = 8080;
// A request keeps its thread until the database or the documentserver answers (A2, A3).
// With one thread, everybody waits for the document of one user.
// So there are a few threads, each with its own connection to the database.
constexpr std::size_t threads = 4;

// The address of the documentserver. compose.yaml sets it.
std::string documentserverUrl() {
    // getenv is not safe when another thread changes the environment, and no thread does that.
    const char* const url = std::getenv("DOCUMENTSERVER_URL"); // NOLINT(concurrency-mt-unsafe)
    return url == nullptr ? "http://documentserver:8080" : url;
}

void status(const drogon::HttpRequestPtr& /*request*/, Callback&& callback) {
    // Drogon hands the callback over, so this function takes it over.
    const Callback respond = std::move(callback);
    respond(drogon::HttpResponse::newHttpJsonResponse(icde::rest::makeStatus()));
}

// The user that the proxy has logged in, from its headers. See docs/login.md.
void gebruiker(const drogon::HttpRequestPtr& request, Callback&& callback) {
    const Callback respond = std::move(callback);
    const icde::rest::IngelogdeGebruiker gebruiker{
        .id = request->getHeader("X-Auth-Request-User"),
        .email = request->getHeader("X-Auth-Request-Email"),
        .naam = request->getHeader("X-Auth-Request-Preferred-Username"),
        .groepen = request->getHeader("X-Auth-Request-Groups"),
    };
    // No header: the request did not pass the login.
    if (gebruiker.id.empty()) {
        const auto response = drogon::HttpResponse::newHttpResponse();
        response->setStatusCode(drogon::k401Unauthorized);
        respond(response);
        return;
    }
    respond(drogon::HttpResponse::newHttpJsonResponse(icde::rest::makeGebruiker(gebruiker)));
}

} // namespace

// The only file that knows both rest and datalaag.
// It creates the repositories, hands them to the handlers, and registers the routes.
int main() {
    // An exception that leaves main ends the program without a message, so log it here.
    try {
        // An empty connection string makes libpq read PGHOST, PGDATABASE, PGUSER and PGPASSWORD.
        // The client has its own thread, so a handler may wait for it (design choice A3).
        const drogon::orm::DbClientPtr database = drogon::orm::DbClient::newPgClient("", threads);

        icde::datalaag::PostgresOpleidingRepository opleidingen{database};
        const icde::applicatie::OpvragenDekkingHandler opvragenDekking{opleidingen};
        const icde::rest::OpvragenDekkingController opvragenDekkingController{opvragenDekking};

        // The handlers get interfaces, so they do not know PostgreSQL or HTTP (Dependency
        // Injection).
        icde::datalaag::PostgresOWERepository owes{database};
        icde::datalaag::PostgresDocumentsjabloonRepository sjablonen{database};
        icde::datalaag::HttpDocumentomzetter omzetter{documentserverUrl()};

        icde::applicatie::BeheerOWEHandler beheerOWE{opleidingen, owes};
        icde::rest::BeheerOWEController beheerOWEController{beheerOWE};
        icde::rest::registerRoutes(beheerOWEController);

        // The only list of the consistentieregels. Add a new rule here (design choice K4).
        const icde::domein::LeeruitkomstGetoetstRegel leeruitkomstGetoetst;
        const icde::domein::LesDraagtBijRegel lesDraagtBij;
        const icde::domein::CriteriumHeeftLesRegel criteriumHeeftLes;
        const icde::domein::CriteriumBeoordeeldRegel criteriumBeoordeeld;
        const icde::domein::ToetsdrukRegel toetsdruk;
        const icde::applicatie::ControleerConsistentieHandler controleerConsistentie{
            owes,
            {
                &leeruitkomstGetoetst,
                &lesDraagtBij,
                &criteriumHeeftLes,
                &criteriumBeoordeeld,
                &toetsdruk,
            }};
        const icde::rest::ControleerConsistentieController controleerConsistentieController{
            controleerConsistentie};
        icde::rest::registerRoutes(controleerConsistentieController);

        icde::applicatie::DeelOnderdeelHandler deelOnderdeel{owes};
        icde::applicatie::HergebruikOnderdeelHandler hergebruikOnderdeel{owes};
        icde::rest::ShareAndReuseController shareAndReuseController{deelOnderdeel,
                                                                    hergebruikOnderdeel};
        icde::rest::registerRoutes(shareAndReuseController);

        icde::applicatie::GenereerDocumentHandler genereerDocument{owes, sjablonen, omzetter};
        icde::rest::GenereerDocumentController genereerDocumentController{genereerDocument};
        icde::rest::registerRoutes(genereerDocumentController);

        drogon::app().registerHandler("/api/status", &status, {drogon::Get});
        drogon::app().registerHandler("/api/gebruiker", &gebruiker, {drogon::Get});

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

        drogon::app().setThreadNum(threads);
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
