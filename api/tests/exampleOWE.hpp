#ifndef API_TESTS_EXAMPLEOWE_HPP
#define API_TESTS_EXAMPLEOWE_HPP

#include <memory>
#include <string>
#include <vector>

#include "Beoordelingscriterium.hpp"
#include "Beoordelingsdimensie.hpp"
#include "EVL.hpp"
#include "Leeruitkomst.hpp"
#include "Les.hpp"
#include "Niveau.hpp"
#include "OWE.hpp"
#include "Planning.hpp"
#include "Rubric.hpp"
#include "SoortToetsmoment.hpp"
#include "Toetsmoment.hpp"

namespace icde::tests {

// A consistent OWE of 8 weeks: one leeruitkomst, criterium, les and toetsmoment, all connected.
// All its onderdelen are shared. Their ids are the code with -LU, -DIM, -LES and -TM.
// Each test starts from this OWE and breaks one thing.
inline std::shared_ptr<domein::OWE> makeExampleOWE(const std::string& code) {
    constexpr int studiepunten = 15;
    constexpr int aantalWeken = 8;
    const auto leeruitkomst = std::make_shared<domein::Leeruitkomst>(
        domein::OnderdeelData{.id = code + "-LU", .gedeeld = true}, 1, "Design");
    const auto criterium = std::make_shared<domein::Beoordelingscriterium>(domein::CriteriumData{
        .id = code + "-CRIT",
        .code = "C1",
        .naam = "Diagram",
        .weging = 100,
        .minimumscore = 4,
        .uitleg = "The diagram is correct",
        .niveaus = {std::make_shared<domein::Niveau>(10, "Fully correct")},
        .leeruitkomsten = {leeruitkomst},
    });
    const std::vector<std::shared_ptr<domein::Beoordelingscriterium>> criteria{criterium};
    const auto dimensie = std::make_shared<domein::Beoordelingsdimensie>(
        domein::OnderdeelData{.id = code + "-DIM", .gedeeld = true}, "Design", criteria);
    const auto les = std::make_shared<domein::Les>(
        domein::OnderdeelData{.id = code + "-LES", .gedeeld = true}, "UML", 2, "Classes", criteria);
    const auto toetsmoment = std::make_shared<domein::Toetsmoment>(
        domein::OnderdeelData{.id = code + "-TM", .gedeeld = true}, "Case",
        domein::SoortToetsmoment::OPDRACHT, 3, 5, criteria);

    return std::make_shared<domein::OWE>(
        domein::OWEData{
            .id = code + "-ID",
            .code = code,
            .naam = "Example",
            .opleidingNaam = "HBO-ICT",
            .studiepunten = studiepunten,
        },
        std::vector<std::shared_ptr<domein::EVL>>{
            std::make_shared<domein::EVL>(code + "-EVL", studiepunten, "Software Design",
                                          std::vector<std::shared_ptr<domein::Leeruitkomst>>{
                                              leeruitkomst,
                                          }),
        },
        std::make_shared<domein::Rubric>(
            std::vector<std::shared_ptr<domein::Beoordelingsdimensie>>{dimensie},
            std::vector<std::shared_ptr<domein::Beoordelingsdimensie>>{}),
        std::make_shared<domein::Planning>(aantalWeken, domein::PlanningData{
                                                            .lessen = {les},
                                                            .toetsmomenten = {toetsmoment},
                                                            .hergebruikteLessen = {},
                                                            .hergebruikteToetsmomenten = {},
                                                        }));
}

// An OWE with one EVL and nothing else.
inline std::shared_ptr<domein::OWE> makeEmptyOWE(const std::string& code) {
    return std::make_shared<domein::OWE>(
        domein::OWEData{
            .id = code + "-ID",
            .code = code,
            .naam = "Empty",
            .opleidingNaam = "HBO-ICT",
            .studiepunten = 4,
        },
        std::vector<std::shared_ptr<domein::EVL>>{
            std::make_shared<domein::EVL>("", 4, "Basics"),
        },
        std::make_shared<domein::Rubric>(), std::make_shared<domein::Planning>(4));
}

} // namespace icde::tests

#endif // API_TESTS_EXAMPLEOWE_HPP
