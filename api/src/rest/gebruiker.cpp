#include "gebruiker.hpp"

#include <json/value.h>

#include <cstddef>
#include <iostream>
#include <string>

namespace icde::rest {

Json::Value makeGebruiker(const IngelogdeGebruiker& gebruiker) {
    std::cout << "rest: makeGebruiker answers GET /api/gebruiker" << '\n' << std::flush;
    Json::Value antwoord;
    antwoord["id"] = gebruiker.id;
    antwoord["email"] = gebruiker.email;
    antwoord["naam"] = gebruiker.naam;

    // "icde,beheer" becomes ["icde", "beheer"].
    antwoord["groepen"] = Json::Value{Json::arrayValue};
    std::size_t begin = 0;
    while (begin < gebruiker.groepen.size()) {
        std::size_t einde = gebruiker.groepen.find(',', begin);
        if (einde == std::string::npos) {
            einde = gebruiker.groepen.size();
        }
        if (einde > begin) {
            antwoord["groepen"].append(gebruiker.groepen.substr(begin, einde - begin));
        }
        begin = einde + 1;
    }
    return antwoord;
}

} // namespace icde::rest
