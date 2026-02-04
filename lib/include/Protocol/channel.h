// Copyright 2026 JesusTouchMe

#ifndef PROTOCOL_CHANNEL_H
#define PROTOCOL_CHANNEL_H 1

#include "Protocol/api.h"
#include "Protocol/error.h"

#include <span>

namespace protocol {
    using byte = unsigned char;

    // nonblocking abstraction over a channel of bytes
    class PROTOCOL_EXPORT Channel {
    public:
        virtual ~Channel() = default;

        virtual Expected<void> close() = 0;
        virtual Expected<size_t> read(std::span<byte> buffer) = 0;
        virtual Expected<size_t> write(std::span<const byte> buffer) = 0;
    };
}

#endif // PROTOCOL_CHANNEL_H
