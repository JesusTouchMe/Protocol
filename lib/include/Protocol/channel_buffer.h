// Copyright 2026 JesusTouchMe

#ifndef PROTOCOL_CHANNEL_BUFFER_H
#define PROTOCOL_CHANNEL_BUFFER_H 1

#include "Protocol/channel.h"

#include <memory>

namespace protocol {
    class PROTOCOL_EXPORT ChannelBuffer {
    public:
        ChannelBuffer(Channel& channel, size_t bufferCapacity);

        Expected<void> fill(size_t minBytes); // fill the buffer from the internal channel until at least `minBytes` bytes are available. no method does this automatically so it's the responsibility of the user to do this

        size_t available() const; // amount of bytes currently available to parse

        Expected<std::span<const byte>> peek(size_t count) const; // non-consuming access to the first `count` bytes in the buffer. errors if not enough bytes
        std::span<const byte> peekAvailable() const; // non-consuming access to the rest of the available bytes in the buffer

        Expected<void> consume(size_t count); // consumes bytes (from peek) that have been parsed successfully

    private:
        Channel& mChannel;

        size_t mBufferCapacity;
        size_t mBufferSize = 0;
        std::unique_ptr<byte[]> mBuffer;

        size_t mRead = 0; // how far into the buffer have we read?
    };

    class PROTOCOL_EXPORT ChannelWriter { // idk if this should go here but it makes most sense
    public:
        ChannelWriter(Channel& channel, size_t bufferCapacity);

        Expected<void> flush();

        size_t pending() const;

        Expected<void> write(byte b);
        Expected<void> write(std::span<const byte> bytes);

    private:
        Channel& mChannel;

        size_t mBufferCapacity;
        size_t mBufferSize = 0;
        std::unique_ptr<byte[]> mBuffer;

        Expected<void> ensureCapacity(size_t minBytes);
    };
}

#endif // PROTOCOL_CHANNEL_BUFFER_H
