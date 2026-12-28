// Pattern: Dependency Injection, makes all objects and connects them.

#include <drogon/HttpAppFramework.h>
#include <drogon/orm/DbClient.h>

#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <exception>
#include <iostream>
#include <string>

#include "AssessmentLoadRule.hpp"
#include "CheckConsistencyController.hpp"
#include "CheckConsistencyHandler.hpp"
#include "CriterionAssessedRule.hpp"
#include "CriterionHasLessonRule.hpp"
#include "GenerateDocumentController.hpp"
#include "GenerateDocumentHandler.hpp"
#include "HttpDocumentConverter.hpp"
#include "LearningOutcomeTestedRule.hpp"
#include "LessonContributesRule.hpp"
#include "ManageCourseUnitController.hpp"
#include "ManageCourseUnitHandler.hpp"
#include "ManageDocumentTemplateController.hpp"
#include "ManageDocumentTemplateHandler.hpp"
#include "ManagePlanningController.hpp"
#include "ManagePlanningHandler.hpp"
#include "ManageRubricController.hpp"
#include "ManageRubricHandler.hpp"
#include "PostgresCourseUnitRepository.hpp"
#include "PostgresDocumentTemplateRepository.hpp"
#include "PostgresProgrammeRepository.hpp"
#include "ReusePartController.hpp"
#include "ReusePartHandler.hpp"
#include "SharePartController.hpp"
#include "SharePartHandler.hpp"
#include "ViewCoverageController.hpp"
#include "ViewCoverageHandler.hpp"
#include "connectDatabase.hpp"
#include "routes.hpp"

namespace {

constexpr std::uint16_t port = 8080;
// A request keeps its thread until the database or the
// documentserver answers (A2, A3).
// With one thread, everybody waits for the document of one user.
// So there are a few threads, each with its own connection to the database.
constexpr std::size_t threads = 4;

// The address of the documentserver. compose.yaml sets it.
std::string documentserverUrl() {
    // getenv is not safe when another thread changes the environment, and
    // no thread does that.
    const char* const url =
        std::getenv("DOCUMENTSERVER_URL"); // NOLINT(concurrency-mt-unsafe)
    return url == nullptr ? "http://documentserver:8080" : url;
}

} // namespace

// The only file that knows both the rest and the data layer.
// It creates the repositories, hands them to the handlers, and
// registers the routes.
int main() {
    // An exception that leaves main ends the program without a
    // message, so log it here.
    try {
        // The client has its own thread, so a handler may wait for
        // it (design choice A3).
        const drogon::orm::DbClientPtr database =
            icde::data::connectDatabase(threads);

        icde::data::PostgresProgrammeRepository programmes{database};
        const icde::application::ViewCoverageHandler viewCoverage{programmes};
        const icde::rest::ViewCoverageController viewCoverageController{
            viewCoverage
        };
        icde::rest::registerRoutes(viewCoverageController);

        // The handlers get interfaces, so they do not know PostgreSQL or HTTP
        // (Dependency Injection).
        icde::data::PostgresCourseUnitRepository courseUnits{database};
        icde::data::PostgresDocumentTemplateRepository documentTemplates{
            database
        };
        icde::data::HttpDocumentConverter converter{documentserverUrl()};

        icde::application::ManageCourseUnitHandler manageCourseUnit{
            programmes,
            courseUnits
        };
        icde::rest::ManageCourseUnitController manageCourseUnitController{
            manageCourseUnit
        };
        icde::rest::registerRoutes(manageCourseUnitController);

        icde::application::ManageRubricHandler manageRubric{courseUnits};
        icde::rest::ManageRubricController manageRubricController{manageRubric};
        icde::rest::registerRoutes(manageRubricController);

        // The only list of the consistency rules. Add a new rule
        // here (design choice K4).
        const icde::domain::LearningOutcomeTestedRule learningOutcomeTested;
        const icde::domain::LessonContributesRule lessonContributes;
        const icde::domain::CriterionHasLessonRule criterionHasLesson;
        const icde::domain::CriterionAssessedRule criterionAssessed;
        const icde::domain::AssessmentLoadRule assessmentLoad;
        const icde::application::CheckConsistencyHandler checkConsistency{
            courseUnits,
            {
                &learningOutcomeTested,
                &lessonContributes,
                &criterionHasLesson,
                &criterionAssessed,
                &assessmentLoad,
            }
        };
        const icde::rest::CheckConsistencyController checkConsistencyController{
            checkConsistency
        };
        icde::rest::registerRoutes(checkConsistencyController);

        // The same rule objects as above, so a warning while planning and the
        // check of the whole course unit cannot differ.
        icde::application::ManagePlanningHandler managePlanning{
            courseUnits,
            lessonContributes,
            assessmentLoad
        };
        icde::rest::ManagePlanningController managePlanningController{
            managePlanning
        };
        icde::rest::registerRoutes(managePlanningController);

        icde::application::SharePartHandler sharePart{courseUnits};
        icde::rest::SharePartController sharePartController{sharePart};
        icde::rest::registerRoutes(sharePartController);

        icde::application::ReusePartHandler reusePart{courseUnits};
        icde::rest::ReusePartController reusePartController{reusePart};
        icde::rest::registerRoutes(reusePartController);

        icde::application::GenerateDocumentHandler generateDocument{
            courseUnits,
            documentTemplates,
            converter
        };
        icde::rest::GenerateDocumentController generateDocumentController{
            generateDocument
        };
        icde::rest::registerRoutes(generateDocumentController);

        icde::application::ManageDocumentTemplateHandler manageTemplate{
            documentTemplates
        };
        icde::rest::ManageDocumentTemplateController manageTemplateController{
            manageTemplate
        };
        icde::rest::registerRoutes(manageTemplateController);

        icde::rest::registerGeneralRoutes();
        icde::rest::registerAccessCheck();

        drogon::app().setThreadNum(threads);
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
