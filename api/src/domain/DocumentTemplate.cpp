// Pattern: Domain Model, Information Expert for the content of a document (K5).

#include "DocumentTemplate.hpp"

#include <algorithm>
#include <map>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

#include "Assessment.hpp"
#include "AssessmentKind.hpp"
#include "CourseUnit.hpp"
#include "Criterion.hpp"
#include "Dimension.hpp"
#include "DocumentKind.hpp"
#include "InvalidInputException.hpp"
#include "LearningOutcome.hpp"
#include "Lesson.hpp"
#include "Level.hpp"
#include "OutcomeUnit.hpp"
#include "Planning.hpp"
#include "Rubric.hpp"
#include "joinTexts.hpp"
#include "validation.hpp"

namespace icde::domain {

namespace {

// The content is Markdown, because the documentserver makes both
// PDF and Word from it.
// This function puts a backslash before each punctuation mark
// in text of the user.
// So a name such as "C# | C++" stays text, and nobody can put commands for
// Pandoc or Typst in it.
std::string asText(const std::string& input) {
    constexpr std::string_view punctuation =
        R"(!"#$%&'()*+,-./:;<=>?@[\]^_`{|}~)";
    std::string text;
    for (const char character : input) {
        if (character == '\n' || character == '\r') {
            // A new line ends a row of a table.
            text += ' ';
            continue;
        }
        if (punctuation.find(character) != std::string_view::npos) {
            text += '\\';
        }
        text += character;
    }
    return text;
}

// One row of a Markdown table.
std::string makeRow(const std::vector<std::string>& cells) {
    return "| " + joinTexts(cells, " | ") + " |\n";
}

// The heading with the text below it.
// Empty when there is no text, because a document has no headings without data.
std::string makeSection(const char* heading, const std::string& text) {
    return text.empty() ? "" : heading + text;
}

std::string writeCodes(const std::vector<CriterionPtr>& criteria) {
    std::vector<std::string> codes;
    codes.reserve(criteria.size());
    for (const auto& criterion : criteria) {
        codes.push_back(asText(criterion->code()));
    }
    return joinTexts(codes, ", ");
}

std::string writeOutcomeUnits(const CourseUnit& courseUnit) {
    std::string rows;
    for (const OutcomeUnitPtr& outcomeUnit : courseUnit.outcomeUnits()) {
        rows += makeRow({
            asText(outcomeUnit->name()),
            std::to_string(outcomeUnit->credits()),
        });
    }
    return makeSection(
        "## Units of learning outcomes\n\n"
        "| Unit | Credits |\n"
        "| --- | --- |\n",
        rows
    );
}

std::string writeLearningOutcomes(const CourseUnit& courseUnit) {
    std::string rows;
    for (const auto& learningOutcome : courseUnit.getLearningOutcomes()) {
        rows += makeRow({
            std::to_string(learningOutcome->number()),
            asText(learningOutcome->description()),
        });
    }
    return makeSection(
        "## Learning outcomes\n\n"
        "| Number | Description |\n"
        "| --- | ------ |\n",
        rows
    );
}

std::string writeCriterion(const Criterion& criterion) {
    std::string text = "#### " + asText(criterion.code()) + " " +
                       asText(criterion.name()) + "\n\n";
    text += "Weight: " + std::to_string(criterion.weight()) + ". ";
    text +=
        "Minimum score: " + std::to_string(criterion.minimumScore()) + ".\n\n";
    text += asText(criterion.explanation()) + "\n\n";
    text += "| Score | Description |\n"
            "| --- | ------ |\n";
    for (const LevelPtr& level : criterion.levels()) {
        text += makeRow(
            {std::to_string(level->score()), asText(level->description())}
        );
    }
    return text + "\n";
}

std::string writeRubric(const CourseUnit& courseUnit) {
    std::string text;
    for (const auto& dimension : courseUnit.rubric().listDimensions()) {
        text += "### " + asText(dimension->name()) + "\n\n";
        for (const auto& criterion : dimension->criteria()) {
            text += writeCriterion(*criterion);
        }
    }
    return makeSection("## Assessment criteria\n\n", text);
}

std::string writeLessons(const CourseUnit& courseUnit) {
    std::string rows;
    for (const auto& lesson : courseUnit.planning().getLessons()) {
        rows += makeRow({
            std::to_string(lesson->week()),
            asText(lesson->name()),
            asText(lesson->description()),
            writeCodes(lesson->criteria()),
        });
    }
    return makeSection(
        "## Lessons\n\n"
        "| Week | Lesson | Description | Criteria |\n"
        "| --- | ---- | ------ | --- |\n",
        rows
    );
}

std::string writeAssessments(const CourseUnit& courseUnit) {
    std::string rows;
    for (const auto& assessment : courseUnit.planning().getAssessments()) {
        const bool isTest =
            assessment->assessmentKind() == AssessmentKind::TEST;
        rows += makeRow({
            asText(assessment->name()),
            isTest ? "test" : "assignment",
            std::to_string(assessment->startWeek()),
            std::to_string(assessment->deadlineWeek()),
            writeCodes(assessment->criteria()),
        });
    }
    return makeSection(
        "## Assessments\n\n"
        "| Assessment | Kind | Start | Deadline | Criteria |\n"
        "| ------ | --- | --- | --- | --- |\n",
        rows
    );
}

std::string writeAssessmentsPerWeek(const CourseUnit& courseUnit) {
    const auto assessments = courseUnit.planning().getAssessments();
    if (assessments.empty()) {
        return "";
    }
    std::string rows;
    for (int week = 1; week <= courseUnit.planning().numberOfWeeks(); ++week) {
        std::vector<std::string> running;
        for (const auto& assessment : assessments) {
            if (assessment->includes(week)) {
                running.push_back(asText(assessment->name()));
            }
        }
        rows += makeRow({std::to_string(week), joinTexts(running, ", ")});
    }
    return makeSection(
        "## Assessments per week\n\n"
        "| Week | Running assessments |\n"
        "| --- | ------ |\n",
        rows
    );
}

// Each part of a document with the function that writes it.
// A table instead of an if per part: a new part is one new line
// and one new function.
// The function gives an empty text when the course unit has
// no data for the part.
// So the check for missing data and the document itself cannot disagree.
using Writer = std::string (*)(const CourseUnit&);

const std::map<std::string, Writer>& writers() {
    static const std::map<std::string, Writer> all{
        {"units of learning outcomes", &writeOutcomeUnits},
        {"learning outcomes", &writeLearningOutcomes},
        {"rubric", &writeRubric},
        {"lessons", &writeLessons},
        {"assessments", &writeAssessments},
        {"assessments per week", &writeAssessmentsPerWeek},
    };
    return all;
}

// The parts that exist, for the message to the user.
std::string listParts() {
    std::vector<std::string> names;
    names.reserve(writers().size());
    for (const auto& [name, writer] : writers()) {
        names.push_back(name);
    }
    return joinTexts(names, ", ");
}

std::string write(const std::string& part, const CourseUnit& courseUnit) {
    return writers().at(part)(courseUnit);
}

std::string_view titleOf(DocumentKind kind) {
    switch (kind) {
    case DocumentKind::COURSE_UNIT_DESCRIPTION:
        return "Course unit description";
    case DocumentKind::OUTCOME_UNIT_DESCRIPTION:
        return "Outcome unit description";
    case DocumentKind::ASSESSMENT_PLAN:
        return "Assessment plan";
    case DocumentKind::ASSESSMENT_FORM:
        return "Assessment form";
    }
    return "Document";
}

} // namespace

DocumentTemplate::DocumentTemplate(DocumentTemplateData data)
    : name_(std::move(data.name)), documentKind_(data.documentKind),
      parts_(std::move(data.parts)), layout_(std::move(data.layout)) {
    requireNotEmpty("The name of the template", name_);
    if (parts_.empty()) {
        throw InvalidInputException{
            "A template has at least one part. Choose from: " + listParts() +
            "."
        };
    }
    // The template checks this itself, so a mistake shows when the
    // administrator saves it, and not when a developer makes a document.
    for (const auto& part : parts_) {
        if (!writers().contains(part)) {
            throw InvalidInputException{
                "The part " + part +
                " does not exist. Choose from: " + listParts() + "."
            };
        }
    }
}

void DocumentTemplate::changeLayout(const std::string& layout) {
    layout_ = layout;
}

std::vector<std::string> DocumentTemplate::findMissingData(
    const CourseUnit& courseUnit,
    const std::vector<std::string>& parts
) const {
    std::vector<std::string> missing;
    for (const auto& part : choose(parts)) {
        if (write(part, courseUnit).empty()) {
            missing.push_back(part);
        }
    }
    return missing;
}

std::string DocumentTemplate::createContent(
    const CourseUnit& courseUnit,
    const std::vector<std::string>& parts
) const {
    std::string content = "# " + std::string{titleOf(documentKind_)} + " " +
                          asText(courseUnit.name()) + "\n\n";
    content += "Code: " + asText(courseUnit.code()) + ". ";
    content += "Programme: " + asText(courseUnit.programmeName()) + ". ";
    content += "Credits: " + std::to_string(courseUnit.credits()) + ". ";
    content +=
        "Duration: " + std::to_string(courseUnit.planning().numberOfWeeks()) +
        " weeks.\n\n";
    for (const auto& part : choose(parts)) {
        content += write(part, courseUnit) + "\n";
    }
    return content;
}

// The parts to write, in the order of the document template and not in
// the order of the user.
// The functional administrator decides the order (UC10).
std::vector<std::string> DocumentTemplate::choose(
    const std::vector<std::string>& parts
) const {
    if (parts.empty()) {
        return parts_;
    }
    for (const auto& part : parts) {
        if (std::ranges::find(parts_, part) == parts_.end()) {
            throw InvalidInputException{
                "The template has no part " + part + "."
            };
        }
    }
    std::vector<std::string> chosen;
    for (const auto& part : parts_) {
        if (std::ranges::find(parts, part) != parts.end()) {
            chosen.push_back(part);
        }
    }
    return chosen;
}

const std::string& DocumentTemplate::name() const {
    return name_;
}

DocumentKind DocumentTemplate::documentKind() const {
    return documentKind_;
}

const std::vector<std::string>& DocumentTemplate::parts() const {
    return parts_;
}

const std::string& DocumentTemplate::layout() const {
    return layout_;
}

} // namespace icde::domain
