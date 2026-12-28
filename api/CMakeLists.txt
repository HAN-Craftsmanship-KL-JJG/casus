cmake_minimum_required(VERSION 3.25)
# The Threads check of the libraries needs a C compiler.
project(icde_api VERSION 0.4.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(Drogon CONFIG REQUIRED)
find_package(jsoncpp CONFIG REQUIRED)
find_package(GTest CONFIG REQUIRED)

# One library per layer of the chapter Building blocks.
# target_link_libraries sets which layer may use which, so a wrong #include fails the build.
# Each library publishes only its own folder, so a layer cannot reach headers it does not link.
# docs/layers.md explains the rules and how the build checks them.
#
# domain and application must link no vcpkg package.
# vcpkg puts the headers of all packages in one folder,
# so one package would make the Drogon headers reachable as well.

add_library(domain
    src/domain/Assessment.cpp
    src/domain/Assessment.hpp
    src/domain/AssessmentKind.hpp
    src/domain/AssessmentLoadRule.cpp
    src/domain/AssessmentLoadRule.hpp
    src/domain/ConsistencyRule.hpp
    src/domain/Copyable.hpp
    src/domain/CourseUnit.cpp
    src/domain/CourseUnit.hpp
    src/domain/CourseUnitPart.cpp
    src/domain/CourseUnitPart.hpp
    src/domain/CourseUnitRepository.hpp
    src/domain/Coverage.cpp
    src/domain/Coverage.hpp
    src/domain/Criterion.cpp
    src/domain/Criterion.hpp
    src/domain/CriterionAssessedRule.cpp
    src/domain/CriterionAssessedRule.hpp
    src/domain/CriterionHasLessonRule.cpp
    src/domain/CriterionHasLessonRule.hpp
    src/domain/Dimension.cpp
    src/domain/Dimension.hpp
    src/domain/DocumentConverter.hpp
    src/domain/DocumentKind.hpp
    src/domain/DocumentTemplate.cpp
    src/domain/DocumentTemplate.hpp
    src/domain/DocumentTemplateRepository.hpp
    src/domain/FileType.hpp
    src/domain/InvalidInputException.cpp
    src/domain/InvalidInputException.hpp
    src/domain/LearningOutcome.cpp
    src/domain/LearningOutcome.hpp
    src/domain/LearningOutcomeTestedRule.cpp
    src/domain/LearningOutcomeTestedRule.hpp
    src/domain/Lesson.cpp
    src/domain/Lesson.hpp
    src/domain/LessonContributesRule.cpp
    src/domain/LessonContributesRule.hpp
    src/domain/Level.cpp
    src/domain/Level.hpp
    src/domain/NotFoundException.hpp
    src/domain/OutcomeUnit.cpp
    src/domain/OutcomeUnit.hpp
    src/domain/Planning.cpp
    src/domain/Planning.hpp
    src/domain/Programme.cpp
    src/domain/Programme.hpp
    src/domain/ProgrammeRepository.hpp
    src/domain/Rubric.cpp
    src/domain/Rubric.hpp
    src/domain/Violation.cpp
    src/domain/Violation.hpp
    src/domain/joinTexts.cpp
    src/domain/joinTexts.hpp
    src/domain/validation.cpp
    src/domain/validation.hpp)
target_include_directories(domain PUBLIC src/domain)

add_library(application
    src/application/CheckConsistencyHandler.cpp
    src/application/CheckConsistencyHandler.hpp
    src/application/GenerateDocumentHandler.cpp
    src/application/GenerateDocumentHandler.hpp
    src/application/ManageCourseUnitHandler.cpp
    src/application/ManageCourseUnitHandler.hpp
    src/application/ManageDocumentTemplateHandler.cpp
    src/application/ManageDocumentTemplateHandler.hpp
    src/application/ManagePlanningHandler.cpp
    src/application/ManagePlanningHandler.hpp
    src/application/ManageRubricHandler.cpp
    src/application/ManageRubricHandler.hpp
    src/application/ReusePartHandler.cpp
    src/application/ReusePartHandler.hpp
    src/application/SharePartHandler.cpp
    src/application/SharePartHandler.hpp
    src/application/ViewCoverageHandler.cpp
    src/application/ViewCoverageHandler.hpp
    src/application/fieldChange.cpp
    src/application/fieldChange.hpp
    src/application/findCourseUnit.cpp
    src/application/findCourseUnit.hpp
    src/application/refuseWhenReused.cpp
    src/application/refuseWhenReused.hpp)
target_include_directories(application PUBLIC src/application)
target_link_libraries(application PUBLIC domain)

add_library(data
    src/data/CourseUnitLoader.cpp
    src/data/CourseUnitLoader.hpp
    src/data/HttpDocumentConverter.cpp
    src/data/HttpDocumentConverter.hpp
    src/data/PostgresCourseUnitRepository.cpp
    src/data/PostgresCourseUnitRepository.hpp
    src/data/PostgresDocumentTemplateRepository.cpp
    src/data/PostgresDocumentTemplateRepository.hpp
    src/data/PostgresProgrammeRepository.cpp
    src/data/PostgresProgrammeRepository.hpp
    src/data/connectDatabase.cpp
    src/data/connectDatabase.hpp
    src/data/transaction.cpp
    src/data/transaction.hpp)
target_include_directories(data PUBLIC src/data)
# PUBLIC, because the constructor of a repository takes a Drogon database client.
target_link_libraries(data PUBLIC domain Drogon::Drogon)

add_library(rest
    src/rest/CheckConsistencyController.cpp
    src/rest/CheckConsistencyController.hpp
    src/rest/GenerateDocumentController.cpp
    src/rest/GenerateDocumentController.hpp
    src/rest/ManageCourseUnitController.cpp
    src/rest/ManageCourseUnitController.hpp
    src/rest/ManageDocumentTemplateController.cpp
    src/rest/ManageDocumentTemplateController.hpp
    src/rest/ManagePlanningController.cpp
    src/rest/ManagePlanningController.hpp
    src/rest/ManageRubricController.cpp
    src/rest/ManageRubricController.hpp
    src/rest/ReusePartController.cpp
    src/rest/ReusePartController.hpp
    src/rest/SharePartController.cpp
    src/rest/SharePartController.hpp
    src/rest/ViewCoverageController.cpp
    src/rest/ViewCoverageController.hpp
    src/rest/access.cpp
    src/rest/access.hpp
    src/rest/answer.cpp
    src/rest/answer.hpp
    src/rest/courseUnitJson.cpp
    src/rest/courseUnitJson.hpp
    src/rest/documentKindJson.cpp
    src/rest/documentKindJson.hpp
    src/rest/routes.cpp
    src/rest/routes.hpp
    src/rest/status.cpp
    src/rest/status.hpp
    src/rest/user.cpp
    src/rest/user.hpp
    src/rest/violationJson.cpp
    src/rest/violationJson.hpp)
target_include_directories(rest PUBLIC src/rest)
target_compile_definitions(rest PRIVATE ICDE_VERSION="${PROJECT_VERSION}")
target_link_libraries(rest PUBLIC application JsonCpp::JsonCpp PRIVATE Drogon::Drogon)

# main.cpp is the only place that knows both the rest and the data layer.
add_executable(icde-api src/main.cpp)
target_link_libraries(icde-api PRIVATE rest data Drogon::Drogon)

enable_testing()
add_executable(icde_tests
    tests/FakeCourseUnitRepository.hpp
    tests/FakeDocumentTemplateRepository.hpp
    tests/FakeProgrammeRepository.hpp
    tests/application/CheckConsistencyHandlerTest.cpp
    tests/application/GenerateDocumentHandlerTest.cpp
    tests/application/ManageCourseUnitHandlerTest.cpp
    tests/application/ManageDocumentTemplateHandlerTest.cpp
    tests/application/ManagePlanningHandlerTest.cpp
    tests/application/ManageRubricHandlerTest.cpp
    tests/application/ReusePartHandlerTest.cpp
    tests/application/SharePartHandlerTest.cpp
    tests/application/ViewCoverageHandlerTest.cpp
    tests/domain/ConsistencyRuleTest.cpp
    tests/domain/CourseUnitTest.cpp
    tests/domain/DocumentTemplateTest.cpp
    tests/domain/ProgrammeTest.cpp
    tests/domain/RubricTest.cpp
    tests/domain/validationTest.cpp
    tests/exampleCourseUnit.hpp
    tests/rest/CheckConsistencyControllerTest.cpp
    tests/rest/GenerateDocumentControllerTest.cpp
    tests/rest/ManageCourseUnitControllerTest.cpp
    tests/rest/ManageDocumentTemplateControllerTest.cpp
    tests/rest/ManagePlanningControllerTest.cpp
    tests/rest/ManageRubricControllerTest.cpp
    tests/rest/ReusePartControllerTest.cpp
    tests/rest/ViewCoverageControllerTest.cpp
    tests/rest/accessTest.cpp
    tests/rest/answerTest.cpp
    tests/rest/statusTest.cpp
    tests/rest/userTest.cpp)
# The unit tests need no database, so they do not link data.
target_include_directories(icde_tests PRIVATE tests)
target_link_libraries(icde_tests PRIVATE rest GTest::gtest_main)
target_compile_definitions(icde_tests PRIVATE ICDE_VERSION="${PROJECT_VERSION}")
include(GoogleTest)
gtest_discover_tests(icde_tests)

# The integration tests use a real PostgreSQL and a running API.
# Without the variables PGHOST and API_URL they skip themselves, see docs/layers.md.
# A program of their own, because only they link data.
add_executable(icde_integration_tests
    tests/FakeDocumentserver.cpp
    tests/FakeDocumentserver.hpp
    tests/api/ApiClient.cpp
    tests/api/ApiClient.hpp
    tests/api/RestApiTest.cpp
    tests/data/HttpDocumentConverterTest.cpp
    tests/data/PostgresCourseUnitRepositoryTest.cpp
    tests/data/PostgresDocumentTemplateRepositoryTest.cpp)
target_include_directories(icde_integration_tests PRIVATE tests tests/api)
target_link_libraries(icde_integration_tests PRIVATE application data GTest::gtest_main)
# One test at a time, because they use the same rows.
gtest_discover_tests(icde_integration_tests PROPERTIES RUN_SERIAL TRUE)

# Two checks that keep the layer rules above enforced. docs/layers.md explains them.
#
# 1. domain and application link only what the rules allow.
get_target_property(domain_links domain LINK_LIBRARIES)
if(domain_links)
    message(FATAL_ERROR "domain may link nothing, but links: ${domain_links}")
endif()
get_target_property(application_links application LINK_LIBRARIES)
if(NOT application_links STREQUAL "domain")
    message(FATAL_ERROR "application may link only domain, but links: ${application_links}")
endif()

# 2. No include with ../ in it.
# The compiler looks in the folder of the file first, so "../data/X.hpp" would reach a
# header of another layer and skip the include folders.
file(GLOB_RECURSE own_files CONFIGURE_DEPENDS src/*.hpp src/*.cpp tests/*.hpp tests/*.cpp)
foreach(own_file IN LISTS own_files)
    file(STRINGS "${own_file}" relative_includes REGEX "#[ \t]*include[ \t]*[\"<][.][.]/")
    if(relative_includes)
        message(FATAL_ERROR "${own_file}: include a header by its name, without ../")
    endif()
endforeach()
