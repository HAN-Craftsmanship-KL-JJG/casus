#include "Documentsjabloon.hpp"

#include <algorithm>
#include <map>
#include <memory>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

#include "Beoordelingscriterium.hpp"
#include "Beoordelingsdimensie.hpp"
#include "EVL.hpp"
#include "Leeruitkomst.hpp"
#include "Les.hpp"
#include "Niveau.hpp"
#include "OWE.hpp"
#include "OngeldigeInvoerException.hpp"
#include "Planning.hpp"
#include "Rubric.hpp"
#include "SoortDocument.hpp"
#include "SoortToetsmoment.hpp"
#include "Toetsmoment.hpp"

namespace icde::domein {

namespace {

// The content is Markdown, because the documentserver makes both PDF and Word from it.
// This function puts a backslash before each punctuation mark in text of the user.
// So a naam such as "C# | C++" stays text, and nobody can put commands for Pandoc or Typst in it.
std::string asText(const std::string& input) {
    std::string text;
    for (const char character : input) {
        const bool punctuation =
            (character >= '!' && character <= '/') || (character >= ':' && character <= '@') ||
            (character >= '[' && character <= '`') || (character >= '{' && character <= '~');
        if (punctuation) {
            text += '\\';
        }
        // A new line ends a row of a table.
        text += character == '\n' || character == '\r' ? ' ' : character;
    }
    return text;
}

std::string criteriumCodes(const std::vector<std::shared_ptr<Beoordelingscriterium>>& criteria) {
    std::string codes;
    for (const auto& criterium : criteria) {
        codes += (codes.empty() ? "" : ", ") + asText(criterium->code());
    }
    return codes;
}

std::string_view soortName(SoortToetsmoment soort) {
    return soort == SoortToetsmoment::TOETS ? "test" : "assignment";
}

std::string writeEVLs(const OWE& owe) {
    std::string text;
    for (const std::shared_ptr<EVL>& evl : owe.evls()) {
        text += "| " + asText(evl->naam()) + " | " + std::to_string(evl->studiepunten()) + " |\n";
    }
    return text.empty()
               ? ""
               : "## Units of learning outcomes (EVL)\n\n| EVL | Credits |\n| --- | --- |\n" + text;
}

std::string writeLeeruitkomsten(const OWE& owe) {
    std::string text;
    for (const auto& leeruitkomst : owe.geefLeeruitkomsten()) {
        text += "| " + std::to_string(leeruitkomst->nummer()) + " | " +
                asText(leeruitkomst->omschrijving()) + " |\n";
    }
    return text.empty()
               ? ""
               : "## Learning outcomes\n\n| Number | Description |\n| --- | ------ |\n" + text;
}

std::string writeRubric(const OWE& owe) {
    std::string text;
    for (const auto& dimensie : owe.rubric().listDimensies()) {
        text += "### " + asText(dimensie->naam()) + "\n\n";
        for (const auto& criterium : dimensie->criteria()) {
            text += "#### " + asText(criterium->code()) + " " + asText(criterium->naam()) +
                    "\n\nWeight: " + std::to_string(criterium->weging()) +
                    ". Minimum score: " + std::to_string(criterium->minimumscore()) + ".\n\n" +
                    asText(criterium->uitleg()) + "\n\n| Score | Description |\n| --- | ------ |\n";
            for (const std::shared_ptr<Niveau>& niveau : criterium->niveaus()) {
                text += "| " + std::to_string(niveau->score()) + " | " +
                        asText(niveau->beschrijving()) + " |\n";
            }
            text += '\n';
        }
    }
    return text.empty() ? "" : "## Assessment criteria\n\n" + text;
}

std::string writeLessen(const OWE& owe) {
    std::string text;
    for (const auto& les : owe.planning().geefLessen()) {
        text += "| " + std::to_string(les->onderwijsweek()) + " | " + asText(les->naam()) + " | " +
                asText(les->beschrijving()) + " | " + criteriumCodes(les->criteria()) + " |\n";
    }
    return text.empty() ? ""
                        : "## Lessons\n\n| Week | Lesson | Description | Criteria |\n"
                          "| --- | ---- | ------ | --- |\n" +
                              text;
}

std::string writeToetsmomenten(const OWE& owe) {
    std::string text;
    for (const auto& toetsmoment : owe.planning().geefToetsmomenten()) {
        text += "| " + asText(toetsmoment->naam()) + " | " +
                std::string{soortName(toetsmoment->soortToetsmoment())} + " | " +
                std::to_string(toetsmoment->startweek()) + " | " +
                std::to_string(toetsmoment->deadlineweek()) + " | " +
                criteriumCodes(toetsmoment->criteria()) + " |\n";
    }
    return text.empty() ? ""
                        : "## Assessments\n\n| Assessment | Kind | Start | Deadline | Criteria "
                          "|\n| ------ | --- | --- | --- | --- |\n" +
                              text;
}

std::string writeToetsmomentenPerWeek(const OWE& owe) {
    const auto toetsmomenten = owe.planning().geefToetsmomenten();
    std::string text;
    for (int week = 1; week <= owe.planning().aantalWeken(); ++week) {
        std::string names;
        for (const auto& toetsmoment : toetsmomenten) {
            if (toetsmoment->omvat(week)) {
                names += (names.empty() ? "" : ", ") + asText(toetsmoment->naam());
            }
        }
        text += "| " + std::to_string(week) + " | " + names + " |\n";
    }
    return toetsmomenten.empty() ? ""
                                 : "## Assessments per week\n\n| Week | Running assessments |\n"
                                   "| --- | ------ |\n" +
                                       text;
}

// Each part of a document with the function that writes it.
// A table instead of an if per part: a new part is one new line and one new function.
// The function gives an empty text when the OWE has no data for the part.
// So the check for missing data and the document itself cannot disagree.
using Writer = std::string (*)(const OWE&);

const std::map<std::string, Writer>& writers() {
    static const std::map<std::string, Writer> all{
        {"units of learning outcomes", &writeEVLs},
        {"learning outcomes", &writeLeeruitkomsten},
        {"rubric", &writeRubric},
        {"lessons", &writeLessen},
        {"assessments", &writeToetsmomenten},
        {"assessments per week", &writeToetsmomentenPerWeek},
    };
    return all;
}

std::string write(const std::string& onderdeel, const OWE& owe) {
    const auto writer = writers().find(onderdeel);
    if (writer == writers().end()) {
        throw OngeldigeInvoerException{"The part " + onderdeel + " does not exist."};
    }
    return writer->second(owe);
}

std::string_view titleOf(SoortDocument soort) {
    switch (soort) {
    case SoortDocument::OWE_BESCHRIJVING:
        return "Course unit description";
    case SoortDocument::EVL_BESCHRIJVING:
        return "EVL description";
    case SoortDocument::TOETSPLANNING:
        return "Assessment plan";
    case SoortDocument::BEOORDELINGSFORMULIER:
        return "Assessment form";
    }
    return "Document";
}

} // namespace

Documentsjabloon::Documentsjabloon(SjabloonData data)
    : naam_(std::move(data.naam)), soortDocument_(data.soortDocument),
      onderdelen_(std::move(data.onderdelen)), opmaak_(std::move(data.opmaak)) {}

std::vector<std::string>
Documentsjabloon::zoekOntbrekendeGegevens(const OWE& owe,
                                          const std::vector<std::string>& onderdelen) const {
    std::vector<std::string> missing;
    for (const auto& onderdeel : choose(onderdelen)) {
        if (write(onderdeel, owe).empty()) {
            missing.push_back(onderdeel);
        }
    }
    return missing;
}

std::string Documentsjabloon::maakInhoud(const OWE& owe,
                                         const std::vector<std::string>& onderdelen) const {
    std::string content =
        "# " + std::string{titleOf(soortDocument_)} + " " + asText(owe.naam()) +
        "\n\nCode: " + asText(owe.code()) + ". Programme: " + asText(owe.opleidingNaam()) +
        ". Credits: " + std::to_string(owe.studiepunten()) +
        ". Duration: " + std::to_string(owe.planning().aantalWeken()) + " weeks.\n\n";
    for (const auto& onderdeel : choose(onderdelen)) {
        content += write(onderdeel, owe) + "\n";
    }
    return content;
}

// The parts to write, in the order of the sjabloon and not in the order of the user.
// The functioneel beheerder decides the order (UC10).
std::vector<std::string>
Documentsjabloon::choose(const std::vector<std::string>& onderdelen) const {
    if (onderdelen.empty()) {
        return onderdelen_;
    }
    for (const auto& onderdeel : onderdelen) {
        if (std::ranges::find(onderdelen_, onderdeel) == onderdelen_.end()) {
            throw OngeldigeInvoerException{"The template has no part " + onderdeel + "."};
        }
    }
    std::vector<std::string> chosen;
    for (const auto& onderdeel : onderdelen_) {
        if (std::ranges::find(onderdelen, onderdeel) != onderdelen.end()) {
            chosen.push_back(onderdeel);
        }
    }
    return chosen;
}

const std::string& Documentsjabloon::naam() const {
    return naam_;
}

SoortDocument Documentsjabloon::soortDocument() const {
    return soortDocument_;
}

const std::vector<std::string>& Documentsjabloon::onderdelen() const {
    return onderdelen_;
}

const std::string& Documentsjabloon::opmaak() const {
    return opmaak_;
}

} // namespace icde::domein
