// Copyright 2026 JesusTouchMe

#ifndef PROTOCOL_BINARY_H
#define PROTOCOL_BINARY_H 1

#include "Protocol/channel_buffer.h"

#include <cstdint>

namespace protocol {
    namespace constants {
        constexpr byte SEGMENT_BITS = 0x7F;
        constexpr byte CONTINUE_BIT = 0x80;
    }

    class PROTOCOL_EXPORT BinaryReader {
    public:
        explicit BinaryReader(ChannelBuffer& buffer);

        ChannelBuffer& buffer();
        const ChannelBuffer& buffer() const; // why would you ever have a const BinaryReader?

        // wrappers for the peek + consume calls of the buffer
        Expected<int8_t> readI8();
        Expected<int16_t> readI16();
        Expected<int32_t> readI32();
        Expected<int64_t> readI64();

        Expected<uint8_t> readU8();
        Expected<uint16_t> readU16();
        Expected<uint32_t> readU32();
        Expected<uint64_t> readU64();

        Expected<float> readF32();
        Expected<double> readF64();

        Expected<int32_t> readVarI32();
        Expected<int64_t> readVarI64();

        Expected<uint32_t> readVarU32();
        Expected<uint64_t> readVarU64();

    private:
        ChannelBuffer& mBuffer;

        template<class T>
        Expected<T> readUInt() {
            static_assert(std::is_unsigned_v<T>);
            constexpr size_t N = sizeof(T);

            auto fillExp = mBuffer.fill(N);
            if (fillExp.hasError()) return std::move(fillExp).takeError();

            auto viewExp = mBuffer.peek(N);
            if (viewExp.hasError()) return std::move(viewExp).takeError();

            auto view = viewExp.value();
            T result = 0;
            for (size_t i = 0; i < N; i++) {
                result = static_cast<T>(result << 8) | static_cast<T>(view[i]);
            }

            auto consumed = mBuffer.consume(N);
            if (consumed.hasError()) return std::move(consumed).takeError();

            return result;
        }
    };

    class PROTOCOL_EXPORT BinaryWriter {
    public:
        explicit BinaryWriter(ChannelWriter& writer);

        ChannelWriter& writer();
        const ChannelWriter& writer() const;

        Expected<void> writeBytes(std::span<const byte> bytes);

        Expected<void> writeI8(int8_t v);
        Expected<void> writeI16(int16_t v);
        Expected<void> writeI32(int32_t v);
        Expected<void> writeI64(int64_t v);

        Expected<void> writeU8(uint8_t v);
        Expected<void> writeU16(uint16_t v);
        Expected<void> writeU32(uint32_t v);
        Expected<void> writeU64(uint64_t v);

        Expected<void> writeF32(float v);
        Expected<void> writeF64(double v);

        Expected<void> writeVarI32(int32_t v);
        Expected<void> writeVarI64(int64_t v);

        Expected<void> writeVarU32(uint32_t v);
        Expected<void> writeVarU64(uint64_t v);

    private:
        ChannelWriter& mWriter;

        template <class T>
        Expected<void> writeUIntBE(T value) {
            static_assert(std::is_unsigned_v<T>);
            constexpr size_t N = sizeof(T);

            byte buf[N];
            for (size_t i = 0; i < N; ++i) {
                buf[N - 1 - i] = static_cast<byte>(value & static_cast<T>(0xFF));
                value = static_cast<T>(value >> 8);
            }
            return mWriter.write(std::span<const byte>(buf, N));
        }
    };
}

#endif // PROTOCOL_BINARY_H
