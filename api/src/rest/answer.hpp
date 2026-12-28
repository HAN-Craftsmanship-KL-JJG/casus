// Pattern: Remote Facade, the answer of every endpoint.

#ifndef API_REST_ANSWER_HPP
#define API_REST_ANSWER_HPP

#include <json/value.h>

#include <functional>
#include <stdexcept>
#include <string>
#include <vector>

namespace icde::rest {

// The answer of an endpoint, without Drogon, so a unit test can check it
// without a web server.
struct Answer {
    int status{};
    // Null when the answer has no body.
    Json::Value body;
};

// The JSON of the request does not follow the contract in openapi.yaml.
class BadMessageException : public std::invalid_argument {
public:
    using std::invalid_argument::invalid_argument;
};

// Another user changed the field first (K8).
class ConflictException : public std::runtime_error {
public:
    using std::runtime_error::runtime_error;
};

// An answer with a message for the user.
[[nodiscard]] Answer makeError(int status, const char* message);

// Runs the action, and turns its result or its exception into an answer.
// The only place that connects an exception to a status code, so every endpoint
// gives the same code for the same mistake. The table is in the chapter
// Concepts, under Errors.
// Any other exception goes on to Drogon, which logs it and answers 500.
[[nodiscard]] Answer run(
    int successStatus,
    const std::function<Json::Value()>& action
);

// Read one field of the request. Throw a BadMessageException
// when it is not there.
[[nodiscard]] std::string readText(
    const Json::Value& message,
    const char* field
);
[[nodiscard]] int readNumber(const Json::Value& message, const char* field);
[[nodiscard]] const Json::Value& readObject(
    const Json::Value& message,
    const char* field
);
[[nodiscard]] const Json::Value& readList(
    const Json::Value& message,
    const char* field
);
[[nodiscard]] std::vector<std::string> readTexts(
    const Json::Value& message,
    const char* field
);
[[nodiscard]] std::vector<int> readNumbers(
    const Json::Value& message,
    const char* field
);

// Reads a text that becomes a part of the path of the API, such as the code of
// a course unit. Throws an InvalidInputException when it has a slash.
[[nodiscard]] std::string readKey(
    const Json::Value& message,
    const char* field
);

// The refusal of a change to a field that another user changed first (K8).
[[nodiscard]] ConflictException changedByAnotherUser();

// Throws that ConflictException when the handler gives false.
void requireChanged(bool changed);

} // namespace icde::rest

#endif // API_REST_ANSWER_HPP
