// Pattern: Gateway, the only code that knows the commands of Pandoc and Typst.

#ifndef DOCUMENTSERVER_CONVERT_HPP
#define DOCUMENTSERVER_CONVERT_HPP

#include <cstdint>
#include <filesystem>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

namespace icde {

enum class Format : std::uint8_t { Pdf, Docx };

// "pdf" or "docx", empty for any other name.
std::optional<Format> parseFormat(const std::string& name);

std::string_view contentType(Format format);

// The Pandoc command that turns the Markdown file `input` into `output`.
std::vector<std::string> pandocCommand(
    Format format,
    const std::filesystem::path& input,
    const std::filesystem::path& output
);

// Turns Markdown into a PDF or Word file with Pandoc. Empty when Pandoc fails.
std::optional<std::string> convert(Format format, const std::string& markdown);

} // namespace icde

#endif // DOCUMENTSERVER_CONVERT_HPP
