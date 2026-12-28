#include "Beoordelingscriterium.hpp"

#include <algorithm>
#include <memory>
#include <string>
#include <utility>
#include <vector>

#include "Leeruitkomst.hpp"
#include "Niveau.hpp"

namespace icde::domein {

Beoordelingscriterium::Beoordelingscriterium(CriteriumData data)
    : id_(std::move(data.id)), code_(std::move(data.code)), naam_(std::move(data.naam)),
      weging_(data.weging), minimumscore_(data.minimumscore), uitleg_(std::move(data.uitleg)),
      niveaus_(std::move(data.niveaus)), leeruitkomsten_(std::move(data.leeruitkomsten)) {}

bool Beoordelingscriterium::toetst(const Leeruitkomst& leeruitkomst) const {
    return std::ranges::any_of(leeruitkomsten_, [&leeruitkomst](const auto& item) {
        return item->isSameAs(leeruitkomst);
    });
}

const std::string& Beoordelingscriterium::id() const {
    return id_;
}

const std::string& Beoordelingscriterium::code() const {
    return code_;
}

const std::string& Beoordelingscriterium::naam() const {
    return naam_;
}

int Beoordelingscriterium::weging() const {
    return weging_;
}

int Beoordelingscriterium::minimumscore() const {
    return minimumscore_;
}

const std::string& Beoordelingscriterium::uitleg() const {
    return uitleg_;
}

const std::vector<std::shared_ptr<Niveau>>& Beoordelingscriterium::niveaus() const {
    return niveaus_;
}

const std::vector<std::shared_ptr<Leeruitkomst>>& Beoordelingscriterium::leeruitkomsten() const {
    return leeruitkomsten_;
}

} // namespace icde::domein
