#ifndef API_APPLICATIE_GENEREERDOCUMENTHANDLER_HPP
#define API_APPLICATIE_GENEREERDOCUMENTHANDLER_HPP

#include <cstddef>
#include <memory>
#include <string>
#include <vector>

#include "Bestandstype.hpp"
#include "Documentomzetter.hpp"
#include "DocumentsjabloonRepository.hpp"
#include "OWERepository.hpp"

namespace icde::domein {
class Documentsjabloon;
} // namespace icde::domein

namespace icde::applicatie {

// Runs UC06. The sjabloon makes the content, and the omzetter makes the file (K5).
// The handler only connects the two, so each can change without the other (Low Coupling).
class GenereerDocumentHandler {
public:
    explicit GenereerDocumentHandler(domein::OWERepository& owes,
                                     domein::DocumentsjabloonRepository& sjablonen,
                                     domein::Documentomzetter& omzetter);
    [[nodiscard]] std::vector<std::shared_ptr<domein::Documentsjabloon>> geefSjablonen() const;
    [[nodiscard]] std::vector<std::byte> genereer(const std::string& oweCode,
                                                  const std::string& sjabloonNaam,
                                                  const std::vector<std::string>& onderdelen,
                                                  domein::Bestandstype bestandstype);

private:
    domein::OWERepository* owes_;
    domein::DocumentsjabloonRepository* sjablonen_;
    domein::Documentomzetter* omzetter_;
};

} // namespace icde::applicatie

#endif // API_APPLICATIE_GENEREERDOCUMENTHANDLER_HPP
