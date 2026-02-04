// Copyright 2026 JesusTouchMe

#ifndef PROTOCOL_CHANNELS_MEMORY_H
#define PROTOCOL_CHANNELS_MEMORY_H 1

#include "Protocol/channel.h"

#include <memory>

namespace protocol {
    class PROTOCOL_EXPORT MemoryChannel : public Channel {
    public:
        explicit MemoryChannel(size_t capacity);

        Expected<void> close() override;
        Expected<size_t> read(std::span<byte> buffer) override;
        Expected<size_t> write(std::span<const byte> buffer) override;

    private:
        size_t mSize = 0;
        size_t mCapacity;
        std::unique_ptr<byte[]> mBuffer;

        size_t mHead = 0;
        size_t mTail = 0;

        bool mOpen = true;

        size_t firstChunkLength(size_t index, size_t maxLength) const;
        size_t readableSpace() const;
        size_t writeableSpace() const;
    };
}

#endif // PROTOCOL_CHANNELS_MEMORY_H
