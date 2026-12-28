cmake_minimum_required(VERSION 3.25)
# The Threads check of the libraries needs a C compiler.
project(icde_api VERSION 0.2.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(Drogon CONFIG REQUIRED)
find_package(jsoncpp CONFIG REQUIRED)
find_package(GTest CONFIG REQUIRED)

# One library per layer of the chapter Architectuur.
# target_link_libraries sets which layer may use which, so a wrong #include fails the build.
# Each library publishes only its own folder, so a layer cannot reach headers it does not link.
# docs/layers.md explains the rules and how the build checks them.
#
# domein and applicatie must link no vcpkg package.
# vcpkg puts the headers of all packages in one folder,
# so one package would make the Drogon headers reachable as well.

add_library(domein
    src/domein/Beoordelingscriterium.cpp
    src/domein/Beoordelingscriterium.hpp
    src/domein/Beoordelingsdimensie.cpp
    src/domein/Beoordelingsdimensie.hpp
    src/domein/Bestandstype.hpp
    src/domein/Consistentieregel.hpp
    src/domein/CriteriumBeoordeeldRegel.cpp
    src/domein/CriteriumBeoordeeldRegel.hpp
    src/domein/CriteriumHeeftLesRegel.cpp
    src/domein/CriteriumHeeftLesRegel.hpp
    src/domein/Dekking.cpp
    src/domein/Dekking.hpp
    src/domein/Documentomzetter.hpp
    src/domein/Documentsjabloon.cpp
    src/domein/Documentsjabloon.hpp
    src/domein/DocumentsjabloonRepository.hpp
    src/domein/EVL.cpp
    src/domein/EVL.hpp
    src/domein/Kopieerbaar.hpp
    src/domein/Leeruitkomst.cpp
    src/domein/Leeruitkomst.hpp
    src/domein/LeeruitkomstGetoetstRegel.cpp
    src/domein/LeeruitkomstGetoetstRegel.hpp
    src/domein/Les.cpp
    src/domein/Les.hpp
    src/domein/LesDraagtBijRegel.cpp
    src/domein/LesDraagtBijRegel.hpp
    src/domein/NotFoundException.hpp
    src/domein/Niveau.cpp
    src/domein/Niveau.hpp
    src/domein/OWE.cpp
    src/domein/OWE.hpp
    src/domein/OWEOnderdeel.cpp
    src/domein/OWEOnderdeel.hpp
    src/domein/OWERepository.hpp
    src/domein/OngeldigeInvoerException.cpp
    src/domein/OngeldigeInvoerException.hpp
    src/domein/Opleiding.cpp
    src/domein/Opleiding.hpp
    src/domein/OpleidingRepository.hpp
    src/domein/Overtreding.cpp
    src/domein/Overtreding.hpp
    src/domein/Planning.cpp
    src/domein/Planning.hpp
    src/domein/Rubric.cpp
    src/domein/Rubric.hpp
    src/domein/SoortDocument.hpp
    src/domein/SoortToetsmoment.hpp
    src/domein/ToetsdrukRegel.cpp
    src/domein/ToetsdrukRegel.hpp
    src/domein/Toetsmoment.cpp
    src/domein/Toetsmoment.hpp
    src/domein/validation.cpp
    src/domein/validation.hpp)
target_include_directories(domein PUBLIC src/domein)

add_library(applicatie
    src/applicatie/BeheerDocumentsjabloonHandler.cpp
    src/applicatie/BeheerDocumentsjabloonHandler.hpp
    src/applicatie/BeheerOWEHandler.cpp
    src/applicatie/BeheerOWEHandler.hpp
    src/applicatie/BeheerPlanningHandler.cpp
    src/applicatie/BeheerPlanningHandler.hpp
    src/applicatie/BeheerRubricHandler.cpp
    src/applicatie/BeheerRubricHandler.hpp
    src/applicatie/ControleerConsistentieHandler.cpp
    src/applicatie/ControleerConsistentieHandler.hpp
    src/applicatie/DeelOnderdeelHandler.cpp
    src/applicatie/DeelOnderdeelHandler.hpp
    src/applicatie/GenereerDocumentHandler.cpp
    src/applicatie/GenereerDocumentHandler.hpp
    src/applicatie/HergebruikOnderdeelHandler.cpp
    src/applicatie/HergebruikOnderdeelHandler.hpp
    src/applicatie/OpvragenDekkingHandler.cpp
    src/applicatie/OpvragenDekkingHandler.hpp
    src/applicatie/findOWE.cpp
    src/applicatie/findOWE.hpp)
target_include_directories(applicatie PUBLIC src/applicatie)
target_link_libraries(applicatie PUBLIC domein)

add_library(datalaag
    src/datalaag/HttpDocumentomzetter.cpp
    src/datalaag/HttpDocumentomzetter.hpp
    src/datalaag/OWELoader.cpp
    src/datalaag/OWELoader.hpp
    src/datalaag/PostgresDocumentsjabloonRepository.cpp
    src/datalaag/PostgresDocumentsjabloonRepository.hpp
    src/datalaag/PostgresOWERepository.cpp
    src/datalaag/PostgresOWERepository.hpp
    src/datalaag/PostgresOpleidingRepository.cpp
    src/datalaag/PostgresOpleidingRepository.hpp
    src/datalaag/transaction.cpp
    src/datalaag/transaction.hpp)
target_include_directories(datalaag PUBLIC src/datalaag)
# PUBLIC, because the constructor of a repository takes a Drogon database client.
target_link_libraries(datalaag PUBLIC domein Drogon::Drogon)

add_library(rest
    src/rest/BeheerOWEController.cpp
    src/rest/BeheerOWEController.hpp
    src/rest/ControleerConsistentieController.cpp
    src/rest/ControleerConsistentieController.hpp
    src/rest/ShareAndReuseController.cpp
    src/rest/ShareAndReuseController.hpp
    src/rest/GenereerDocumentController.cpp
    src/rest/GenereerDocumentController.hpp
    src/rest/OpvragenDekkingController.cpp
    src/rest/OpvragenDekkingController.hpp
    src/rest/answer.cpp
    src/rest/answer.hpp
    src/rest/gebruiker.cpp
    src/rest/gebruiker.hpp
    src/rest/courseUnitJson.cpp
    src/rest/courseUnitJson.hpp
    src/rest/routes.cpp
    src/rest/routes.hpp
    src/rest/status.cpp
    src/rest/status.hpp)
target_include_directories(rest PUBLIC src/rest)
target_compile_definitions(rest PRIVATE ICDE_VERSION="${PROJECT_VERSION}")
target_link_libraries(rest PUBLIC applicatie JsonCpp::JsonCpp PRIVATE Drogon::Drogon)

# main.cpp is the only place that knows both rest and datalaag.
add_executable(icde-api src/main.cpp)
target_link_libraries(icde-api PRIVATE rest datalaag Drogon::Drogon)

enable_testing()
add_executable(icde_tests
    tests/FakeOWERepository.hpp
    tests/FakeOpleidingRepository.hpp
    tests/exampleOWE.hpp
    tests/domein/ConsistentieregelTest.cpp
    tests/domein/DocumentsjabloonTest.cpp
    tests/domein/OWETest.cpp
    tests/domein/opleiding_test.cpp
    tests/applicatie/BeheerOWEHandlerTest.cpp
    tests/applicatie/ControleerConsistentieHandlerTest.cpp
    tests/applicatie/GenereerDocumentHandlerTest.cpp
    tests/applicatie/HergebruikOnderdeelHandlerTest.cpp
    tests/applicatie/opvragen_dekking_handler_test.cpp
    tests/rest/AnswerTest.cpp
    tests/rest/BeheerOWEControllerTest.cpp
    tests/rest/ControleerConsistentieControllerTest.cpp
    tests/rest/gebruiker_test.cpp
    tests/rest/opvragen_dekking_controller_test.cpp
    tests/rest/status_test.cpp)
# The unit tests need no database, so they do not link datalaag.
target_include_directories(icde_tests PRIVATE tests)
target_link_libraries(icde_tests PRIVATE rest GTest::gtest_main)
target_compile_definitions(icde_tests PRIVATE ICDE_VERSION="${PROJECT_VERSION}")
include(GoogleTest)
gtest_discover_tests(icde_tests)

# The integration tests use a real PostgreSQL. Without PGHOST they skip themselves.
# A program of their own, because only they link datalaag.
add_executable(icde_integration_tests tests/datalaag/PostgresOWERepositoryTest.cpp)
target_link_libraries(icde_integration_tests PRIVATE applicatie datalaag GTest::gtest_main)
# One test at a time, because they use the same rows.
gtest_discover_tests(icde_integration_tests PROPERTIES RUN_SERIAL TRUE)

# Two checks that keep the layer rules above enforced. docs/layers.md explains them.
#
# 1. domein and applicatie link only what the rules allow.
get_target_property(domein_links domein LINK_LIBRARIES)
if(domein_links)
    message(FATAL_ERROR "domein may link nothing, but links: ${domein_links}")
endif()
get_target_property(applicatie_links applicatie LINK_LIBRARIES)
if(NOT applicatie_links STREQUAL "domein")
    message(FATAL_ERROR "applicatie may link only domein, but links: ${applicatie_links}")
endif()

# 2. No include with ../ in it.
# The compiler looks in the folder of the file first, so "../datalaag/X.hpp" would reach a
# header of another layer and skip the include folders.
file(GLOB_RECURSE own_files CONFIGURE_DEPENDS src/*.hpp src/*.cpp tests/*.hpp tests/*.cpp)
foreach(own_file IN LISTS own_files)
    file(STRINGS "${own_file}" relative_includes REGEX "#[ \t]*include[ \t]*[\"<][.][.]/")
    if(relative_includes)
        message(FATAL_ERROR "${own_file}: include a header by its name, without ../")
    endif()
endforeach()
