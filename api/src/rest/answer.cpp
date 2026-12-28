#include "answer.hpp"

#include <json/value.h>

#include <functional>
#include <string>

#include "NotFoundException.hpp"
#include "OngeldigeInvoerException.hpp"

namespace icde::rest {

namespace {

constexpr int badMessage = 400;
constexpr int notFound = 404;
constexpr int conflict = 409;
constexpr int invalidInput = 422;

Answer makeError(int status, const char* melding) {
    Json::Value body;
    body["message"] = melding;
    return {.status = status, .body = body};
}

const Json::Value& findField(const Json::Value& message, const char* field) {
    // isMember fails on JSON that is no object, such as a list.
    if (!message.isObject() || !message.isMember(field)) {
        throw BadMessageException{std::string{"The field "} + field + " is missing."};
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
    } catch (const domein::NotFoundException& error) {
        // Before OngeldigeInvoerException, because it is a kind of that exception.
        return makeError(notFound, error.what());
    } catch (const domein::OngeldigeInvoerException& error) {
        return makeError(invalidInput, error.what());
    }
}

std::string readText(const Json::Value& message, const char* field) {
    const Json::Value& value = findField(message, field);
    if (!value.isString()) {
        throw BadMessageException{std::string{"The field "} + field + " is not a text."};
    }
    return value.asString();
}

int readNumber(const Json::Value& message, const char* field) {
    const Json::Value& value = findField(message, field);
    if (!value.isInt()) {
        throw BadMessageException{std::string{"The field "} + field + " is not a whole number."};
    }
    return value.asInt();
}

} // namespace icde::rest
