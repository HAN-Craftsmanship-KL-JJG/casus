// Pattern: Adapter and Gateway, for the documentserver (A2).

#ifndef API_DATA_HTTPDOCUMENTCONVERTER_HPP
#define API_DATA_HTTPDOCUMENTCONVERTER_HPP

#include <trantor/net/EventLoopThread.h>

#include <cstddef>
#include <string>
#include <vector>

#include "DocumentConverter.hpp"
#include "FileType.hpp"

namespace icde::data {

// The DocumentConverter that asks the documentserver to make the
// file (design choice A2).
// It translates the call of the domain to the HTTP request of the
// documentserver (Adapter).
// Only this class knows that request (Gateway).
class HttpDocumentConverter : public domain::DocumentConverter {
public:
    // The url is the address of the documentserver, such as
    // http://documentserver:8080.
    explicit HttpDocumentConverter(std::string url);

    // Throws a std::runtime_error when the documentserver
    // does not make the file.
    [[nodiscard]] std::vector<std::byte> convert(
        const std::string& content,
        const std::string& layout,
        domain::FileType fileType
    ) const override;

private:
    std::string url_;
    // The HTTP client works on its own thread.
    // The thread of the request waits for the answer, so it cannot
    // receive the answer itself.
    trantor::EventLoopThread thread_;
    trantor::EventLoop* loop_;
};

} // namespace icde::data

#endif // API_DATA_HTTPDOCUMENTCONVERTER_HPP
