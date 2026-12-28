#include <drogon/HttpAppFramework.h>
#include <drogon/orm/DbClient.h>

#include <cstdint>
#include <exception>
#include <iostream>

#include "PostgresProgrammeRepository.hpp"
#include "ViewCoverageController.hpp"
#include "ViewCoverageHandler.hpp"
#include "routes.hpp"

namespace {

constexpr std::uint16_t port = 8080;

} // namespace

// The only file that knows both the rest and the data layer.
// It creates the repositories, hands them to the handlers, and
// registers the routes.
int main() {
    // An exception that leaves main ends the program without a
    // message, so log it here.
    try {
        // An empty connection string makes libpq read PGHOST, PGDATABASE,
        // PGUSER and PGPASSWORD.
        // The client has its own thread, so a handler may wait for
        // it (design choice A3).
        const drogon::orm::DbClientPtr database =
            drogon::orm::DbClient::newPgClient("", 1);

        icde::data::PostgresProgrammeRepository programmes{database};
        const icde::application::ViewCoverageHandler viewCoverage{programmes};
        const icde::rest::ViewCoverageController viewCoverageController{
            viewCoverage
        };
        icde::rest::registerRoutes(viewCoverageController);

        icde::rest::registerGeneralRoutes();

        // Only /tmp is writable in the container.
        drogon::app().setUploadPath("/tmp/uploads");
        drogon::app().addListener("0.0.0.0", port);
        drogon::app().run();
    } catch (const std::exception& error) {
        std::cerr << "icde-api stops: " << error.what() << '\n';
        return 1;
    } catch (...) {
        std::cerr << "icde-api stops: unknown exception" << '\n';
        return 1;
    }
    return 0;
}
