// Pattern: tests the Remote Facade, through HTTP.

#include <gtest/gtest.h>
#include <json/value.h>

#include <cstdlib>
#include <memory>
#include <string>

#include "ApiClient.hpp"
#include "FakeDocumentserver.hpp"

namespace {

constexpr int succeeded = 200;
constexpr int created = 201;
constexpr int deleted = 204;
constexpr int badMessage = 400;
constexpr int notAllowed = 403;
constexpr int notFound = 404;
constexpr int conflict = 409;
constexpr int invalidInput = 422;
constexpr int maximumCodeLength = 50;

// The path of something in course unit A or B, or of the course unit itself.
std::string unitA(const std::string& path = "") {
    return "/api/course-units/API-A" + path;
}

std::string unitB(const std::string& path = "") {
    return "/api/course-units/API-B" + path;
}

// Integration tests of the whole application server: each call goes through
// HTTP, the controller, the handler, the domain and PostgreSQL.
// They need a running API, and API_URL with its address.
// Without API_URL they are skipped, like the tests of the repositories.
// The domain rules have unit tests, so there is one test per use case here.
class RestApiTest : public testing::Test {
protected:
    void SetUp() override {
        // NOLINTNEXTLINE(concurrency-mt-unsafe): one thread
        const char* const url = std::getenv("API_URL");
        if (url == nullptr) {
            GTEST_SKIP() << "API_URL is not set, so there is no API to test";
        }
        url_ = url;
        // One account can have several roles.
        api_ = std::make_unique<icde::tests::ApiClient>(
            url_,
            "course-developer,programme-coordinator,functional-administrator"
        );
        cleanUp();
        ASSERT_EQ(createCourseUnit("API-A"), created);
        ASSERT_EQ(createCourseUnit("API-B"), created);
    }

    void TearDown() override {
        if (api_) {
            cleanUp();
        }
    }

    [[nodiscard]] const icde::tests::ApiClient& api() const {
        return *api_;
    }

    // The API for a user with only this group.
    [[nodiscard]] icde::tests::ApiClient apiFor(
        const std::string& group
    ) const {
        return {url_, group};
    }

    [[nodiscard]] int createCourseUnit(const std::string& code) const {
        const auto answer = api_->post(
            "/api/course-units",
            R"({"programmeName": "ICT", "code": ")" + code + R"(",
                "name": "First", "credits": 15, "numberOfWeeks": 8,
                "outcomeUnitName": "Design", "outcomeUnitCredits": 15})"
        );
        return answer.status;
    }

    // Gives course unit A a learning outcome, and a criterion that tests it.
    void addRubric() const {
        const auto learningOutcome = api_->post(
            unitA("/learning-outcomes"),
            R"({"number": 1, "description": "Draw a diagram",
                "outcomeUnitName": "Design"})"
        );
        const auto dimension = api_->post(
            unitA("/dimensions"),
            R"({"name": "Diagrams", "criterion": {
                "code": "C1", "name": "Class diagram", "weight": 40,
                "minimumScore": 4, "explanation": "",
                "levels": [{"score": 4, "description": "Enough"}],
                "learningOutcomeNumbers": [1]}})"
        );
        ASSERT_EQ(learningOutcome.status, created);
        ASSERT_EQ(dimension.status, created);
    }

    // Gives course unit A a lesson, and returns its id.
    [[nodiscard]] std::string addLesson() const {
        const auto lesson = api_->post(
            unitA("/lessons"),
            R"({"name": "UML", "week": 2, "description": "Classes",
                "criterionCodes": []})"
        );
        EXPECT_EQ(lesson.status, created);
        return api_->get(unitA()).json["lessons"][0]["id"].asString();
    }

private:
    // B first, because it reuses parts of A.
    void cleanUp() const {
        (void)api_->remove(unitB());
        (void)api_->remove(unitA());
    }

    std::string url_;
    std::unique_ptr<icde::tests::ApiClient> api_;
};

} // namespace

TEST_F(RestApiTest, GivesTheStatusAndTheUser) {
    EXPECT_EQ(api().get("/api/status").json["name"].asString(), "icde-api");
    EXPECT_EQ(api().get("/api/user").json["name"].asString(), "test");
}

// UC01.
TEST_F(RestApiTest, ManagesACourseUnit) {
    EXPECT_EQ(createCourseUnit("API-A"), invalidInput);
    // The column of the code has at most 50 characters (K13).
    EXPECT_EQ(
        createCourseUnit(std::string(maximumCodeLength + 1, 'A')),
        invalidInput
    );
    const auto first = api().patch(
        unitA(),
        R"({"field": "name", "oldValue": "First", "newValue": "By Jan"})"
    );
    EXPECT_EQ(first.status, succeeded);
    // Piet started from the old name, so Jan was first (K8).
    const auto late = api().patch(
        unitA(),
        R"({"field": "name", "oldValue": "First", "newValue": "By Piet"})"
    );
    EXPECT_EQ(late.status, conflict);
    EXPECT_FALSE(late.json["message"].asString().empty());

    const auto courseUnit = api().get(unitA());
    EXPECT_EQ(courseUnit.status, succeeded);
    EXPECT_EQ(courseUnit.json["name"].asString(), "By Jan");
    EXPECT_EQ(courseUnit.json["outcomeUnits"][0]["name"].asString(), "Design");

    EXPECT_EQ(api().remove(unitB()).status, deleted);
    EXPECT_EQ(api().get(unitB()).status, notFound);
}

TEST_F(RestApiTest, RefusesAMessageThatIsNoJson) {
    EXPECT_EQ(api().post("/api/course-units", "no JSON").status, badMessage);
    EXPECT_EQ(api().post("/api/course-units", "{}").status, badMessage);
}

// UC02, with a space in the path.
TEST_F(RestApiTest, ManagesOutcomeUnitsAndLearningOutcomes) {
    const std::string outcomeUnits = unitA("/outcome-units");
    const auto added =
        api().post(outcomeUnits, R"({"name": "Clean Code", "credits": 5})");
    EXPECT_EQ(added.status, created);
    EXPECT_EQ(api().remove(outcomeUnits + "/Clean Code").status, deleted);

    addRubric();
    const auto courseUnit = api().get(unitA()).json;
    ASSERT_EQ(courseUnit["outcomeUnits"].size(), 1);
    ASSERT_EQ(courseUnit["learningOutcomes"].size(), 1);
    const auto changed = api().patch(
        unitA(
            "/learning-outcomes/" +
            courseUnit["learningOutcomes"][0]["id"].asString()
        ),
        R"({"field": "number", "oldValue": "1", "newValue": "2"})"
    );
    EXPECT_EQ(changed.status, succeeded);
    EXPECT_EQ(
        api().get(unitA()).json["learningOutcomes"][0]["number"].asInt(),
        2
    );
}

// UC03.
TEST_F(RestApiTest, ManagesAssessmentCriteria) {
    addRubric();
    const std::string criteria = unitA("/dimensions/Diagrams/criteria");
    const auto added = api().post(
        criteria,
        R"({"code": "C2", "name": "Sequence diagram", "weight": 60,
            "minimumScore": 4, "explanation": "",
            "levels": [{"score": 4, "description": "Enough"}],
            "learningOutcomeNumbers": [1]})"
    );
    const auto changed = api().patch(
        criteria + "/C1",
        R"({"field": "weight", "oldValue": "40", "newValue": "30"})"
    );
    EXPECT_EQ(added.status, created);
    EXPECT_EQ(changed.status, succeeded);
    EXPECT_EQ(api().remove(criteria + "/C2").status, deleted);

    const auto left = api().get(unitA("/criteria")).json;
    ASSERT_EQ(left.size(), 1);
    EXPECT_EQ(left[0]["weight"].asInt(), 30);
}

// UC04 and UC05: a lesson without a criterion breaks BR2.
TEST_F(RestApiTest, WarnsAboutALessonWithoutACriterion) {
    addRubric();
    const auto lessonId = addLesson();

    const auto changed = api().patch(
        unitA("/lessons/" + lessonId),
        R"({"field": "week", "oldValue": "2", "newValue": "3"})"
    );
    EXPECT_EQ(changed.status, succeeded);
    ASSERT_EQ(changed.json.size(), 1);
    EXPECT_EQ(changed.json[0]["rule"].asString(), "BR2");

    // The lesson, the criterion without a lesson and without an assessment.
    EXPECT_EQ(api().get(unitA("/violations")).json.size(), 3);
}

// UC11.
TEST_F(RestApiTest, ManagesAnAssessmentPlan) {
    addRubric();
    const auto added = api().post(
        unitA("/assessments"),
        R"({"name": "Case", "kind": "ASSIGNMENT", "startWeek": 2,
            "deadlineWeek": 6, "criterionCodes": ["C1"]})"
    );
    EXPECT_EQ(added.status, created);
    const auto assessment = api().get(unitA()).json["assessments"][0];
    EXPECT_EQ(assessment["criterionCodes"][0].asString(), "C1");

    // The course unit has 8 weeks (BR5).
    const auto tooLate = api().patch(
        unitA("/assessments/" + assessment["id"].asString()),
        R"({"field": "deadlineWeek", "oldValue": "6", "newValue": "9"})"
    );
    EXPECT_EQ(tooLate.status, invalidInput);
}

// UC04 and UC11: a lesson without criteria, such as a copy, gets them later.
TEST_F(RestApiTest, ChangesTheCriteriaOfALessonAndAnAssessment) {
    addRubric();
    const auto lesson = unitA("/lessons/" + addLesson()) + "/criteria/C1";
    EXPECT_EQ(api().put(lesson).status, succeeded);
    EXPECT_EQ(
        api().get(unitA()).json["lessons"][0]["criterionCodes"][0].asString(),
        "C1"
    );
    const auto violations = api().remove(lesson);
    EXPECT_EQ(violations.status, succeeded);
    EXPECT_EQ(violations.json[0]["rule"].asString(), "BR2");

    const auto added = api().post(
        unitA("/assessments"),
        R"({"name": "Exam", "kind": "TEST", "startWeek": 2, "deadlineWeek": 4,
            "criterionCodes": []})"
    );
    ASSERT_EQ(added.status, created);
    const auto partId =
        api().get(unitA()).json["assessments"][0]["id"].asString();
    const auto assessment = unitA("/assessments/" + partId + "/criteria/");
    EXPECT_EQ(api().put(assessment + "C1").status, succeeded);
    EXPECT_EQ(api().remove(assessment + "C1").status, succeeded);
    EXPECT_EQ(api().put(assessment + "C9").status, invalidInput);
}

// UC07 and UC09.
TEST_F(RestApiTest, SharesAndReusesALesson) {
    const auto lessonId = addLesson();
    const std::string part = "/parts/" + lessonId;
    EXPECT_EQ(api().put(unitA(part + "/shared")).status, succeeded);
    EXPECT_FALSE(api().get(unitB("/shared-parts")).json.empty());

    const auto reused = api().put(unitB("/reused-parts/" + lessonId));
    const auto copied =
        api().post(unitB("/copies"), R"({"partId": ")" + lessonId + R"("})");
    EXPECT_EQ(reused.status, succeeded);
    EXPECT_EQ(copied.status, created);
    EXPECT_EQ(api().get(unitB()).json["lessons"].size(), 2);
    // B still uses the lesson (BR13).
    EXPECT_EQ(api().remove(unitA(part)).status, invalidInput);

    const std::string reference = unitB("/reused-parts/" + lessonId);
    EXPECT_EQ(api().remove(reference).status, deleted);
    EXPECT_EQ(api().remove(reference).status, notFound);
    EXPECT_EQ(api().remove(unitA(part)).status, deleted);
}

// UC07, 4B. The lesson of course unit A uses a criterion that B does not have.
TEST_F(RestApiTest, RefusesToReuseALessonWithoutItsDimension) {
    addRubric();
    const auto lesson = api().post(
        unitA("/lessons"),
        R"({"name": "UML", "week": 2, "description": "Classes",
            "criterionCodes": ["C1"]})"
    );
    ASSERT_EQ(lesson.status, created);
    const auto courseUnit = api().get(unitA()).json;
    const auto lessonId = courseUnit["lessons"][0]["id"].asString();
    const auto dimensionId = courseUnit["dimensions"][0]["id"].asString();
    for (const auto& partId : {lessonId, dimensionId}) {
        const auto shared = api().put(unitA("/parts/" + partId + "/shared"));
        ASSERT_EQ(shared.status, succeeded);
    }

    const std::string path = "/reused-parts/";
    EXPECT_EQ(api().put(unitB(path + lessonId)).status, invalidInput);
    EXPECT_EQ(api().put(unitB(path + dimensionId)).status, succeeded);
    EXPECT_EQ(api().put(unitB(path + lessonId)).status, succeeded);
}

// UC08.
TEST_F(RestApiTest, ShowsTheCoverageOfAProgramme) {
    addRubric();

    const auto courseUnits = api().get("/api/programmes/ICT/course-units");
    EXPECT_GE(courseUnits.json.size(), 2);

    const auto coverage = api().get("/api/programmes/ICT/coverage").json;
    ASSERT_FALSE(coverage.empty());
    EXPECT_TRUE(coverage[0].isMember("complete"));
    EXPECT_EQ(api().get("/api/programmes/None/coverage").status, notFound);
    EXPECT_FALSE(api().get("/api/programmes").json.empty());
}

// UC06. The answer is a file and no JSON.
TEST_F(RestApiTest, GeneratesADocument) {
    icde::tests::FakeDocumentserver::start();
    addRubric();

    const auto document = api().post(
        unitA("/documents"),
        R"({"templateName": "Course unit description", "parts": ["rubric"]})"
    );
    // An empty list means all parts, and course unit A has no lessons.
    const auto incomplete = api().post(
        unitA("/documents"),
        R"({"templateName": "Course unit description", "parts": []})"
    );

    EXPECT_EQ(document.status, created);
    EXPECT_EQ(document.contentType, "application/pdf");
    EXPECT_FALSE(document.text.empty());
    EXPECT_EQ(incomplete.status, invalidInput);
}

// UC10.
TEST_F(RestApiTest, ManagesADocumentTemplate) {
    const std::string path = "/api/document-templates/API TEST";
    // From an earlier run that stopped halfway.
    (void)api().remove(path);
    const std::string documentTemplate =
        R"({"name": "API TEST", "documentKind": "ASSESSMENT_PLAN",
            "parts": ["assessments"], "layout": ""})";

    const auto first = api().post("/api/document-templates", documentTemplate);
    const auto second = api().post("/api/document-templates", documentTemplate);
    const auto changed = api().patch(
        path,
        R"({"field": "layout", "oldValue": "", "newValue": "#strong[Plan]"})"
    );
    const auto documentTemplates = api().get("/api/document-templates").json;
    const auto removed = api().remove(path);

    EXPECT_EQ(first.status, created);
    EXPECT_EQ(second.status, invalidInput);
    EXPECT_EQ(changed.status, succeeded);
    EXPECT_GE(documentTemplates.size(), 2);
    EXPECT_EQ(removed.status, deleted);
    EXPECT_EQ(api().remove(path).status, notFound);
}

// The roles of the actors (C1).
TEST_F(RestApiTest, LetsAGuestReadAndChangeNothing) {
    addRubric();
    const auto guest = apiFor("guest");

    EXPECT_EQ(guest.get(unitA()).status, succeeded);
    EXPECT_EQ(guest.get(unitA("/violations")).status, succeeded);
    EXPECT_EQ(guest.get("/api/programmes/ICT/coverage").status, succeeded);

    const auto refused = guest.remove(unitA());
    EXPECT_EQ(refused.status, notAllowed);
    EXPECT_FALSE(refused.json["message"].asString().empty());
    EXPECT_EQ(api().get(unitA()).status, succeeded);
}

TEST_F(RestApiTest, LetsEachRoleDoOnlyItsOwnUseCases) {
    const auto lessonId = addLesson();
    const auto share = unitA("/parts/" + lessonId + "/shared");
    const auto developer = apiFor("course-developer");
    const auto coordinator = apiFor("programme-coordinator");
    const auto administrator = apiFor("functional-administrator");

    EXPECT_EQ(developer.put(share).status, notAllowed);
    EXPECT_EQ(administrator.put(share).status, notAllowed);
    EXPECT_EQ(coordinator.put(share).status, succeeded);

    // An empty message is refused after the check of the role.
    const std::string documentTemplates = "/api/document-templates";
    EXPECT_EQ(developer.post(documentTemplates, "{}").status, notAllowed);
    EXPECT_EQ(coordinator.post(documentTemplates, "{}").status, notAllowed);
    EXPECT_EQ(administrator.post(documentTemplates, "{}").status, badMessage);

    EXPECT_EQ(coordinator.remove(unitA()).status, notAllowed);
    EXPECT_EQ(administrator.remove(unitA()).status, notAllowed);
    EXPECT_EQ(developer.remove(unitA()).status, deleted);
}

TEST_F(RestApiTest, RefusesAnAccountWithoutARole) {
    // The team group is no role.
    EXPECT_EQ(apiFor("developers").get(unitA()).status, notAllowed);
    EXPECT_EQ(apiFor("").get(unitA()).status, notAllowed);
}
