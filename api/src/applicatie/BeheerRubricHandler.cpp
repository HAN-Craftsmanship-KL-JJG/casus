#include "BeheerRubricHandler.hpp"

#include <map>
#include <string>
#include <vector>

#include "OWERepository.hpp"

namespace icde::applicatie {

BeheerRubricHandler::BeheerRubricHandler(domein::OWERepository& owes) : owes_(&owes) {}

void BeheerRubricHandler::toevoegenDimensie(const std::string& /*oweCode*/,
                                            const std::string& /*naam*/,
                                            const std::string& /*criteriumCode*/,
                                            const std::string& /*criteriumNaam*/, int /*weging*/,
                                            int /*minimumscore*/, const std::string& /*uitleg*/,
                                            const std::map<int, std::string>& /*niveaus*/,
                                            const std::vector<int>& /*leeruitkomstNummers*/) {}

void BeheerRubricHandler::toevoegenCriterium(const std::string& /*oweCode*/,
                                             const std::string& /*dimensieNaam*/,
                                             const std::string& /*code*/,
                                             const std::string& /*naam*/, int /*weging*/,
                                             int /*minimumscore*/, const std::string& /*uitleg*/,
                                             const std::map<int, std::string>& /*niveaus*/,
                                             const std::vector<int>& /*leeruitkomstNummers*/) {}

void BeheerRubricHandler::verwijderCriterium(const std::string& /*oweCode*/,
                                             const std::string& /*dimensieNaam*/,
                                             const std::string& /*code*/) {}

} // namespace icde::applicatie
