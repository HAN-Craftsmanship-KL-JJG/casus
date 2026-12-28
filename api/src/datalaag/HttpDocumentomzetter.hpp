#ifndef API_DATALAAG_HTTPDOCUMENTOMZETTER_HPP
#define API_DATALAAG_HTTPDOCUMENTOMZETTER_HPP

#include <trantor/net/EventLoopThread.h>

#include <cstddef>
#include <string>
#include <vector>

#include "Bestandstype.hpp"
#include "Documentomzetter.hpp"

namespace icde::datalaag {

// The Documentomzetter that asks the documentserver to make the file (design choice A2).
// It translates the call of the domein to the HTTP request of the documentserver (Adapter).
// Only this class knows that request (Gateway).
class HttpDocumentomzetter : public domein::Documentomzetter {
public:
    // The url is the address of the documentserver, such as http://documentserver:8080.
    explicit HttpDocumentomzetter(std::string url);

    // Throws a std::runtime_error when the documentserver does not make the file.
    [[nodiscard]] std::vector<std::byte> zetOm(const std::string& inhoud, const std::string& opmaak,
                                               domein::Bestandstype bestandstype) const override;

private:
    std::string url_;
    // The HTTP client works on its own thread.
    // The thread of the request waits for the answer, so it cannot receive the answer itself.
    trantor::EventLoopThread thread_;
    trantor::EventLoop* loop_;
};

} // namespace icde::datalaag

#endif // API_DATALAAG_HTTPDOCUMENTOMZETTER_HPP
