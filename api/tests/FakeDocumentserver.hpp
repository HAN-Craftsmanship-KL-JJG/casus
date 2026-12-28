// Pattern: Service Stub, for the documentserver.

#ifndef API_TESTS_FAKEDOCUMENTSERVER_HPP
#define API_TESTS_FAKEDOCUMENTSERVER_HPP

#include <thread>

namespace icde::tests {

// A web server inside the test program that stands in for the documentserver.
// The document that it makes is the path and the text of the request, so a
// test can check what arrived.
// The real one needs Pandoc and Typst, and documentserver/ has its own tests.
class FakeDocumentserver {
public:
    static constexpr const char* url = "http://127.0.0.1:8081";

    // Starts the server at the first call. Drogon has one server per
    // program, so all tests share it.
    static void start();

    FakeDocumentserver(const FakeDocumentserver&) = delete;
    FakeDocumentserver(FakeDocumentserver&&) = delete;
    FakeDocumentserver& operator=(const FakeDocumentserver&) = delete;
    FakeDocumentserver& operator=(FakeDocumentserver&&) = delete;

private:
    FakeDocumentserver();
    ~FakeDocumentserver();

    std::thread thread_;
};

} // namespace icde::tests

#endif // API_TESTS_FAKEDOCUMENTSERVER_HPP
