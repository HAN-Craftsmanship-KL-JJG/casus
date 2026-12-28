// Pattern: Remote Facade, the path of every endpoint.

#ifndef API_REST_ROUTES_HPP
#define API_REST_ROUTES_HPP

#include "CheckConsistencyController.hpp"
#include "GenerateDocumentController.hpp"
#include "ManageCourseUnitController.hpp"
#include "ManageDocumentTemplateController.hpp"
#include "ManagePlanningController.hpp"
#include "ManageRubricController.hpp"
#include "ReusePartController.hpp"
#include "SharePartController.hpp"
#include "ViewCoverageController.hpp"

namespace icde::rest {

// Tell Drogon which controller answers which path of openapi.yaml.
// These functions are here and not in main.cpp, so main.cpp only creates
// and connects objects.
// The controllers do not know Drogon, so a unit test needs no web server.
// Each controller must exist as long as the server runs.
void registerRoutes(const ViewCoverageController& controller);
void registerRoutes(ManageCourseUnitController& controller);
void registerRoutes(ManageRubricController& controller);
void registerRoutes(ManagePlanningController& controller);
void registerRoutes(const CheckConsistencyController& controller);
void registerRoutes(SharePartController& controller);
void registerRoutes(ReusePartController& controller);
void registerRoutes(GenerateDocumentController& controller);
void registerRoutes(ManageDocumentTemplateController& controller);

// Lets Drogon check the roles of the user before each action (C1).
// In one place in front of all actions, so a controller needs no check.
void registerAccessCheck();

// The routes that belong to no use case: the version and the logged-in user.
void registerGeneralRoutes();

} // namespace icde::rest

#endif // API_REST_ROUTES_HPP
