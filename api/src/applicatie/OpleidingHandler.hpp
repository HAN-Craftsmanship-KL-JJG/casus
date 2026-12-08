#ifndef API_APPLICATIE_OPLEIDINGHANDLER_HPP
#define API_APPLICATIE_OPLEIDINGHANDLER_HPP

#include <optional>
#include <string>

#include "Opleiding.hpp"
#include "OpleidingRepository.hpp"

namespace icde::applicatie {

// Mock handler: shows that the applicatie uses the domein only through its interfaces.
// The handlers from the chapter Klassendiagram replace it.
class OpleidingHandler {
public:
    explicit OpleidingHandler(const domein::OpleidingRepository& opleidingen);

    [[nodiscard]] std::optional<domein::Opleiding> geefOpleiding(const std::string& naam) const;

private:
    // A pointer, not a reference, so the handler can be copied (C.12).
    const domein::OpleidingRepository* opleidingen_;
};

} // namespace icde::applicatie

#endif // API_APPLICATIE_OPLEIDINGHANDLER_HPP
