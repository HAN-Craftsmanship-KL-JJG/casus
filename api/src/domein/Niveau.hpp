#ifndef API_DOMEIN_NIVEAU_HPP
#define API_DOMEIN_NIVEAU_HPP

#include <string>

namespace icde::domein {

class Niveau {
public:
    Niveau(int score, std::string beschrijving);

    [[nodiscard]] int score() const;
    [[nodiscard]] const std::string& beschrijving() const;

private:
    int score_{};
    std::string beschrijving_;
};

} // namespace icde::domein

#endif // API_DOMEIN_NIVEAU_HPP
