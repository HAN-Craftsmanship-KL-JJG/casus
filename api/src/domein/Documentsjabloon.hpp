#ifndef API_DOMEIN_DOCUMENTSJABLOON_HPP
#define API_DOMEIN_DOCUMENTSJABLOON_HPP

#include <string>
#include <vector>

#include "SoortDocument.hpp"

namespace icde::domein {

class OWE;

// The fields of a sjabloon, see CriteriumData for the reason of this struct.
struct SjabloonData {
    std::string naam;
    SoortDocument soortDocument{};
    // The parts of the document, in the order of the document, such as "learning outcomes".
    // Documentsjabloon.cpp has the list of all parts.
    std::vector<std::string> onderdelen;
    // The layout, as Typst code such as `#set text(size: 11pt)`.
    std::string opmaak;
};

// Makes the content of a document from an OWE, without layout (design choice K5).
// The sjabloon does this, because it knows which parts the document has (Information Expert).
// OWE then needs no knowledge of documents (High Cohesion).
class Documentsjabloon {
public:
    explicit Documentsjabloon(SjabloonData data);

    // Both operations use all parts of the sjabloon when the list onderdelen is empty (flow 3A).
    [[nodiscard]] std::vector<std::string>
    zoekOntbrekendeGegevens(const OWE& owe, const std::vector<std::string>& onderdelen) const;
    [[nodiscard]] std::string maakInhoud(const OWE& owe,
                                         const std::vector<std::string>& onderdelen) const;

    [[nodiscard]] const std::string& naam() const;
    [[nodiscard]] SoortDocument soortDocument() const;
    [[nodiscard]] const std::vector<std::string>& onderdelen() const;
    [[nodiscard]] const std::string& opmaak() const;

private:
    std::string naam_;
    SoortDocument soortDocument_{};
    std::vector<std::string> onderdelen_;
    std::string opmaak_;
    [[nodiscard]] std::vector<std::string> choose(const std::vector<std::string>& onderdelen) const;
};

} // namespace icde::domein

#endif // API_DOMEIN_DOCUMENTSJABLOON_HPP
