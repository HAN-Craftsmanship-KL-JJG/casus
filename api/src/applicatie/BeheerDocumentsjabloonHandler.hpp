#ifndef API_APPLICATIE_BEHEERDOCUMENTSJABLOONHANDLER_HPP
#define API_APPLICATIE_BEHEERDOCUMENTSJABLOONHANDLER_HPP

#include <string>
#include <vector>

#include "DocumentsjabloonRepository.hpp"
#include "SoortDocument.hpp"

namespace icde::applicatie {

class BeheerDocumentsjabloonHandler {
public:
    explicit BeheerDocumentsjabloonHandler(domein::DocumentsjabloonRepository& sjablonen);
    void toevoegenSjabloon(const std::string& naam, domein::SoortDocument soort,
                           const std::vector<std::string>& onderdelen, const std::string& opmaak);

private:
    domein::DocumentsjabloonRepository* sjablonen_;
};

} // namespace icde::applicatie

#endif // API_APPLICATIE_BEHEERDOCUMENTSJABLOONHANDLER_HPP
