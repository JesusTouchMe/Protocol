// Copyright 2026 JesusTouchMe

#ifndef PROTOCOL_ERROR_H
#define PROTOCOL_ERROR_H 1

#include <optional>

#include "Protocol/api.h"

#include <string>
#include <variant>

namespace protocol {
    enum class ErrorCode {
        // generic errors
        InvalidArgument,
        LimitExceeded,
        BufferOverflow,

        // special case
        WouldBlock,

        // channel-specific
        ChannelClosed,
        ChannelReadFailed,
        ChannelWriteFailed,

        // parsing
        MalformedVarInt,
    };

    class PROTOCOL_EXPORT Error {
    public:
        Error(ErrorCode code, std::string message);

        ErrorCode code() const;
        std::string_view message() const;

    private:
        ErrorCode mCode;
        std::string mMessage;
    };

    template<class T>
    class PROTOCOL_EXPORT Expected {
    public:
        Expected(T value) : mData(std::move(value)) {}
        Expected(Error error) : mData(std::move(error)) {}

        bool hasValue() const { return std::holds_alternative<T>(mData); }
        bool hasError() const { return std::holds_alternative<Error>(mData); }

        T& value() { return std::get<T>(mData); }
        const T& value() const { return std::get<T>(mData); }

        Error&& takeError() && { return std::move(std::get<Error>(mData)); }
        const Error& error() const { return std::get<Error>(mData); }

    private:
        std::variant<T, Error> mData;
    };

    template<>
    class PROTOCOL_EXPORT Expected<void> {
    public:
        Expected() : mError(std::nullopt) {}
        Expected(Error error) : mError(std::move(error)) {}

        bool hasValue() const { return !mError.has_value(); }
        bool hasError() const { return mError.has_value(); }

        Error takeError() && { return std::move(*mError); }
        const Error& error() const { return *mError; }

    private:
        std::optional<Error> mError;
    };
}

#endif // PROTOCOL_ERROR_H
