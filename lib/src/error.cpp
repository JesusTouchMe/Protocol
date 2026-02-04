// Copyright 2026 JesusTouchMe

#include "Protocol/error.h"

namespace protocol {
    Error::Error(ErrorCode code, std::string message)
        : mCode(code)
        , mMessage(std::move(message)) {}

    ErrorCode Error::code() const {
        return mCode;
    }

    std::string_view Error::message() const {
        return mMessage;
    }
}
