#ifndef API_DOMAIN_DOCUMENTCONVERTER_HPP
#define API_DOMAIN_DOCUMENTCONVERTER_HPP

#include <cstddef>
#include <string>
#include <vector>

#include "FileType.hpp"

namespace icde::domain {

class DocumentConverter {
public:
    virtual ~DocumentConverter() = default;

    [[nodiscard]] virtual std::vector<std::byte> convert(
        const std::string& content,
        const std::string& layout,
        FileType fileType
    ) const = 0;
};

} // namespace icde::domain

#endif // API_DOMAIN_DOCUMENTCONVERTER_HPP
