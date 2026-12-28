// Pattern: Remote Facade, the answer of every endpoint.

#include "answer.hpp"

#include <json/value.h>

#include <functional>
#include <string>
#include <vector>

#include "InvalidInputException.hpp"
#include "NotFoundException.hpp"

namespace icde::rest {

namespace {

constexpr int badMessage = 400;
constexpr int notFound = 404;
constexpr int conflict = 409;
constexpr int invalidInput = 422;

Answer makeError(int status, const char* message) {
    Json::Value body;
    body["message"] = message;
    return {.status = status, .body = body};
}

const Json::Value& findField(const Json::Value& message, const char* field) {
    // isMember fails on JSON that is no object, such as a list.
    if (!message.isObject() || !message.isMember(field)) {
        throw BadMessageException{
            std::string{"The field "} + field + " is missing."
        };
    }
    return message[field];
}

} // namespace

Answer run(int successStatus, const std::function<Json::Value()>& action) {
    try {
        return {.status = successStatus, .body = action()};
    } catch (const BadMessageException& error) {
        return makeError(badMessage, error.what());
    } catch (const ConflictException& error) {
        return makeError(conflict, error.what());
    } catch (const domain::NotFoundException& error) {
        // Before InvalidInputException, because it is a kind of that exception.
        return makeError(notFound, error.what());
    } catch (const domain::InvalidInputException& error) {
        return makeError(invalidInput, error.what());
    }
}

std::string readText(const Json::Value& message, const char* field) {
    const Json::Value& value = findField(message, field);
    if (!value.isString()) {
        throw BadMessageException{
            std::string{"The field "} + field + " is not a text."
        };
    }
    return value.asString();
}

int readNumber(const Json::Value& message, const char* field) {
    const Json::Value& value = findField(message, field);
    if (!value.isInt()) {
        throw BadMessageException{
            std::string{"The field "} + field + " is not a whole number."
        };
    }
    return value.asInt();
}

const Json::Value& readObject(const Json::Value& message, const char* field) {
    const Json::Value& value = findField(message, field);
    if (!value.isObject()) {
        throw BadMessageException{
            std::string{"The field "} + field + " is not an object."
        };
    }
    return value;
}

const Json::Value& readList(const Json::Value& message, const char* field) {
    const Json::Value& value = findField(message, field);
    if (!value.isArray()) {
        throw BadMessageException{
            std::string{"The field "} + field + " is not a list."
        };
    }
    return value;
}

std::vector<std::string> readTexts(
    const Json::Value& message,
    const char* field
) {
    std::vector<std::string> texts;
    for (const auto& item : readList(message, field)) {
        if (!item.isString()) {
            throw BadMessageException{
                std::string{"The list "} + field +
                " has an item that is no text."
            };
        }
        texts.push_back(item.asString());
    }
    return texts;
}

std::vector<int> readNumbers(const Json::Value& message, const char* field) {
    std::vector<int> numbers;
    for (const auto& item : readList(message, field)) {
        if (!item.isInt()) {
            throw BadMessageException{
                std::string{"The list "} + field +
                " has an item that is no whole number."
            };
        }
        numbers.push_back(item.asInt());
    }
    return numbers;
}

// A slash splits the path, so the API could never find the object again.
// This is a rule of HTTP and not of education, so it is here
// and not in the domain.
std::string readKey(const Json::Value& message, const char* field) {
    auto key = readText(message, field);
    if (key.find('/') != std::string::npos) {
        throw domain::InvalidInputException{
            std::string{"The field "} + field + " cannot contain a /."
        };
    }
    return key;
}

ConflictException changedByAnotherUser() {
    return ConflictException{
        "Someone else has changed this field in the meantime."
    };
}

void requireChanged(bool changed) {
    if (!changed) {
        throw changedByAnotherUser();
    }
}

} // namespace icde::rest
