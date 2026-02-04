// Copyright 2026 JesusTouchMe

#include "Protocol/channel_buffer.h"

#include <cstring>

namespace protocol {
    ChannelBuffer::ChannelBuffer(Channel& channel, size_t bufferCapacity)
        : mChannel(channel)
        , mBufferCapacity(bufferCapacity)
        , mBuffer(std::make_unique<byte[]>(bufferCapacity)) {}

    Expected<void> ChannelBuffer::fill(size_t minBytes) {
        while (mBufferSize < minBytes) {
            size_t writePos = mRead + mBufferSize;
            if (writePos == mBufferCapacity) {
                if (mRead > 0) {
                    std::memmove(mBuffer.get(), mBuffer.get() + mRead, mBufferSize);
                    mRead = 0;
                    writePos = mBufferSize;
                } else {
                    return Error{ErrorCode::BufferOverflow, "ChannelBuffer full"};
                }
            }

            size_t space = mBufferCapacity - writePos;
            auto read = mChannel.read({mBuffer.get() + writePos, space});

            if (read.hasError()) {
                if (read.error().code() == ErrorCode::WouldBlock && mBufferSize >= minBytes) {
                    return {};
                }
                return std::move(read).takeError();
            }

            mBufferSize += read.value();
        }

        return {};
    }

    size_t ChannelBuffer::available() const {
        return mBufferSize;
    }

    Expected<std::span<const byte>> ChannelBuffer::peek(size_t count) const {
        if (count > mBufferSize) return Error(ErrorCode::InvalidArgument, "count >= mBufferSize");
        return std::span<const byte>(mBuffer.get() + mRead, count);
    }

    std::span<const byte> ChannelBuffer::peekAvailable() const {
        return {mBuffer.get() + mRead, mBufferSize};
    }

    Expected<void> ChannelBuffer::consume(size_t count) {
        if (count > mBufferSize) return Error(ErrorCode::InvalidArgument, "count >= mBufferSize");
        mRead += count;
        mBufferSize -= count;
        return {};
    }

    ChannelWriter::ChannelWriter(Channel& channel, size_t bufferCapacity)
        : mChannel(channel)
        , mBufferCapacity(bufferCapacity)
        , mBuffer(std::make_unique<byte[]>(bufferCapacity)) {}

    Expected<void> ChannelWriter::flush() {
        if (mBufferSize == 0) return {};

        size_t totalWritten = 0;
        while (mBufferSize > 0) {
            auto written = mChannel.write({mBuffer.get() + totalWritten, mBufferSize});
            if (written.hasError()) {
                if (written.error().code() == ErrorCode::WouldBlock && mBufferSize > 0) {
                    std::memmove(mBuffer.get(), mBuffer.get() + totalWritten, mBufferSize);
                }
                return std::move(written).takeError();
            }

            mBufferSize -= written.value();
            totalWritten += written.value();
        }

        return {};
    }

    size_t ChannelWriter::pending() const {
        return mBufferSize;
    }

    Expected<void> ChannelWriter::write(byte b) {
        if (auto err = ensureCapacity(1); err.hasError()) {
            return err;
        }

        mBuffer[mBufferSize++] = b;
        return {};
    }

    Expected<void> ChannelWriter::write(std::span<const byte> bytes) {
        if (bytes.size() > mBufferCapacity) return Error(ErrorCode::LimitExceeded, "bytes.size() > mBufferCapacity");

        if (auto err = ensureCapacity(bytes.size()); err.hasError()) {
            return err;
        }

        std::memcpy(mBuffer.get() + mBufferSize, bytes.data(), bytes.size());

        mBufferSize += bytes.size();

        return {};
    }

    Expected<void> ChannelWriter::ensureCapacity(size_t minBytes) {
        while (mBufferSize + minBytes > mBufferCapacity) {
            auto flushed = flush();
            if (flushed.hasError()) {
                if (flushed.error().code() == ErrorCode::WouldBlock && mBufferSize + minBytes <= mBufferCapacity) {
                    break; // we are fine if it's a partial flush, but we can fit everything after
                }
                return flushed;
            }
        }

        return {};
    }
}
