// Copyright 2026 JesusTouchMe

#include "Protocol/channels/memory.h"

#include <cstring>

namespace protocol {
    MemoryChannel::MemoryChannel(size_t capacity)
        : mCapacity(capacity)
        , mBuffer(std::make_unique<byte[]>(capacity)) {}

    Expected<void> MemoryChannel::close() {
        if (!mOpen) return Error(ErrorCode::ChannelClosed, "already closed");
        mOpen = false;
        return {};
    }

    Expected<size_t> MemoryChannel::read(std::span<byte> buffer) {
        if (mSize == 0) {
            if (mOpen) return Error(ErrorCode::WouldBlock, "no data");
            else return Error(ErrorCode::ChannelClosed, "channel closed");
        }

        size_t n = std::min(buffer.size(), mSize);

        size_t n1 = firstChunkLength(mHead, n);
        std::memcpy(buffer.data(), mBuffer.get() + mHead, n1);

        size_t n2 = n - n1;
        if (n2) std::memcpy(buffer.data() + n1, mBuffer.get(), n2);

        mHead = (mHead + n) % mCapacity;
        mSize -= n;

        return n;
    }

    Expected<size_t> MemoryChannel::write(std::span<const byte> buffer) {
        if (!mOpen) return Error(ErrorCode::ChannelClosed, "channel closed");
        if (mSize == mCapacity) return Error(ErrorCode::WouldBlock, "buffer full");

        size_t n = std::min(buffer.size(), mCapacity - mSize);

        size_t n1 = firstChunkLength(mTail, n);
        std::memcpy(mBuffer.get() + mTail, buffer.data(), n1);

        size_t n2 = n - n1;
        if (n2) std::memcpy(mBuffer.get(), buffer.data() + n1, n2);

        mTail = (mTail + n) % mCapacity;
        mSize += n;

        return n;
    }

    size_t MemoryChannel::firstChunkLength(size_t index, size_t maxLength) const {
        size_t toEnd = mCapacity - index;
        return (maxLength < toEnd) ? maxLength : toEnd;
    }

    size_t MemoryChannel::readableSpace() const {
        return mSize;
    }

    size_t MemoryChannel::writeableSpace() const {
        return mCapacity - mSize;
    }
}
