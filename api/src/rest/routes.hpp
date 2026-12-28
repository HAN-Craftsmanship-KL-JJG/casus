#ifndef API_REST_ROUTES_HPP
#define API_REST_ROUTES_HPP

#include "BeheerOWEController.hpp"
#include "ControleerConsistentieController.hpp"
#include "GenereerDocumentController.hpp"
#include "ShareAndReuseController.hpp"

namespace icde::rest {

// Tell Drogon which controller answers which path of openapi.yaml.
// These functions are here and not in main.cpp, so main.cpp only creates and connects objects.
// The controllers do not know Drogon, so a unit test needs no web server.
// Each controller must exist as long as the server runs.
void registerRoutes(BeheerOWEController& controller);
void registerRoutes(const ControleerConsistentieController& controller);
void registerRoutes(ShareAndReuseController& controller);
void registerRoutes(GenereerDocumentController& controller);

} // namespace icde::rest

#endif // API_REST_ROUTES_HPP
