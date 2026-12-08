#include "BeheerOWEHandler.hpp"

#include <string>

#include "OWERepository.hpp"
#include "OpleidingRepository.hpp"

namespace icde::applicatie {

BeheerOWEHandler::BeheerOWEHandler(domein::OpleidingRepository& opleidingen,
                                   domein::OWERepository& owes)
    : opleidingen_(&opleidingen), owes_(&owes) {}

void BeheerOWEHandler::maakOWE(const std::string& /*opleidingNaam*/, const std::string& /*code*/,
                               const std::string& /*naam*/, int /*studiepunten*/,
                               int /*aantalWeken*/, const std::string& /*evlNaam*/,
                               int /*evlStudiepunten*/) {}

void BeheerOWEHandler::toevoegenEVL(const std::string& /*oweCode*/, const std::string& /*naam*/,
                                    int /*studiepunten*/) {}

void BeheerOWEHandler::toevoegenLeeruitkomst(const std::string& /*oweCode*/,
                                             const std::string& /*evlNaam*/, int /*nummer*/,
                                             const std::string& /*omschrijving*/) {}

void BeheerOWEHandler::verwijderOnderdeel(const std::string& /*oweCode*/,
                                          const std::string& /*onderdeelId*/) {}

void BeheerOWEHandler::verwijderEVL(const std::string& /*oweCode*/,
                                    const std::string& /*evlNaam*/) {}

void BeheerOWEHandler::verwijderOWE(const std::string& /*oweCode*/) {}

} // namespace icde::applicatie
