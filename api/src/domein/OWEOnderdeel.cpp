#include "OWEOnderdeel.hpp"

#include <string>
#include <utility>

namespace icde::domein {

OWEOnderdeel::OWEOnderdeel(OnderdeelData data) : id_(std::move(data.id)), gedeeld_(data.gedeeld) {}

void OWEOnderdeel::deel() {
    gedeeld_ = true;
}

const std::string& OWEOnderdeel::id() const {
    return id_;
}

bool OWEOnderdeel::isShared() const {
    return gedeeld_;
}

bool OWEOnderdeel::isSameAs(const OWEOnderdeel& andere) const {
    // Two new onderdelen both have an empty id, but they are not the same onderdeel.
    return this == &andere || (!id_.empty() && id_ == andere.id_);
}

} // namespace icde::domein
