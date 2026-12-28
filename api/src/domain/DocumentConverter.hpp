// Pattern: Separated Interface: HttpDocumentConverter in the data layer
// implements it (Adapter, K5).

#ifndef API_DOMAIN_DOCUMENTCONVERTER_HPP
#define API_DOMAIN_DOCUMENTCONVERTER_HPP

#include <cstddef>
#include <string>
#include <vector>

#include "FileType.hpp"

namespace icde::domain {

// Makes a file from the content and the layout (design choices A2 and K5).
// The domain does not know that another server does this (Dependency
// Inversion Principle).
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
