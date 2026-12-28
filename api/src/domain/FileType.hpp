// Pattern: Domain Model, the kinds of a file.

#ifndef API_DOMAIN_FILETYPE_HPP
#define API_DOMAIN_FILETYPE_HPP

#include <cstdint>

namespace icde::domain {

enum class FileType : std::uint8_t { PDF, WORD };

} // namespace icde::domain

#endif // API_DOMAIN_FILETYPE_HPP
