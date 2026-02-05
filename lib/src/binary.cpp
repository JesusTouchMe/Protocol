// Copyright 2026 JesusTouchMe

#include "Protocol/binary.h"

namespace protocol {
    BinaryReader::BinaryReader(ChannelBuffer& buffer)
        : mBuffer(buffer) {}

    ChannelBuffer& BinaryReader::buffer() {
        return mBuffer;
    }

    const ChannelBuffer& BinaryReader::buffer() const {
        return mBuffer;
    }

    Expected<int8_t> BinaryReader::readI8() {
        auto u = readU8();
        if (u.hasError()) return std::move(u).takeError();
        return static_cast<int8_t>(u.value());
    }

    Expected<int16_t> BinaryReader::readI16() {
        auto u = readU16();
        if (u.hasError()) return std::move(u).takeError();
        return static_cast<int16_t>(u.value());
    }

    Expected<int32_t> BinaryReader::readI32() {
        auto u = readU32();
        if (u.hasError()) return std::move(u).takeError();
        return static_cast<int32_t>(u.value());
    }

    Expected<int64_t> BinaryReader::readI64() {
        auto u = readU64();
        if (u.hasError()) return std::move(u).takeError();
        return static_cast<int64_t>(u.value());
    }

    Expected<uint8_t> BinaryReader::readU8() {
        return readUInt<uint8_t>();
    }

    Expected<uint16_t> BinaryReader::readU16() {
        return readUInt<uint16_t>();
    }

    Expected<uint32_t> BinaryReader::readU32() {
        return readUInt<uint32_t>();
    }

    Expected<uint64_t> BinaryReader::readU64() {
        return readUInt<uint64_t>();
    }

    Expected<float> BinaryReader::readF32() {
        auto bits = readU32();
        if (bits.hasError()) return std::move(bits).takeError();
        return std::bit_cast<float>(bits.value());
    }

    Expected<double> BinaryReader::readF64() {
        auto bits = readU64();
        if (bits.hasError()) return std::move(bits).takeError();
        return std::bit_cast<double>(bits.value());
    }

    Expected<int32_t> BinaryReader::readVarI32() {
        auto u = readVarU32();
        if (u.hasError()) return std::move(u).takeError();
        return static_cast<int32_t>(u.value());
    }

    Expected<int64_t> BinaryReader::readVarI64() {
        auto u = readVarU64();
        if (u.hasError()) return std::move(u).takeError();
        return static_cast<int64_t>(u.value());
    }

    Expected<uint32_t> BinaryReader::readVarU32() {
        uint32_t value = 0;
        uint32_t position = 0;

        while (true) {
            Expected<byte> currentByte = readU8();
            if (currentByte.hasError()) return std::move(currentByte).takeError();

            value |= (currentByte.value() & constants::SEGMENT_BITS) << position;

            if ((currentByte.value() & constants::CONTINUE_BIT) == 0) break;

            position += 7;

            if (position >= 32) return Error(ErrorCode::MalformedVarInt, "VarInt too big");
        }

        return value;
    }

    Expected<uint64_t> BinaryReader::readVarU64() {
        uint64_t value = 0;
        uint32_t position = 0;

        while (true) {
            Expected<byte> currentByte = readU8();
            if (currentByte.hasError()) return std::move(currentByte).takeError();

            value |= (currentByte.value() & constants::SEGMENT_BITS) << position;

            if ((currentByte.value() & constants::CONTINUE_BIT) == 0) break;

            position += 7;

            if (position >= 64) return Error(ErrorCode::MalformedVarInt, "VarLong too big");
        }

        return value;
    }

    BinaryWriter::BinaryWriter(ChannelWriter& writer)
    : mWriter(writer) {}

    ChannelWriter& BinaryWriter::writer() {
        return mWriter;
    }

    const ChannelWriter& BinaryWriter::writer() const {
        return mWriter;
    }

    Expected<void> BinaryWriter::writeBytes(std::span<const byte> bytes) {
        return mWriter.write(bytes);
    }

    Expected<void> BinaryWriter::writeU8(uint8_t v) {
        return mWriter.write(static_cast<byte>(v));
    }

    Expected<void> BinaryWriter::writeU16(uint16_t v) {
        return writeUIntBE<uint16_t>(v);
    }

    Expected<void> BinaryWriter::writeU32(uint32_t v) {
        return writeUIntBE<uint32_t>(v);
    }

    Expected<void> BinaryWriter::writeU64(uint64_t v) {
        return writeUIntBE<uint64_t>(v);
    }

    Expected<void> BinaryWriter::writeI8(int8_t v) {
        return writeU8(static_cast<uint8_t>(v));
    }

    Expected<void> BinaryWriter::writeI16(int16_t v) {
        return writeU16(static_cast<uint16_t>(v));
    }

    Expected<void> BinaryWriter::writeI32(int32_t v) {
        return writeU32(static_cast<uint32_t>(v));
    }

    Expected<void> BinaryWriter::writeI64(int64_t v) {
        return writeU64(static_cast<uint64_t>(v));
    }

    Expected<void> BinaryWriter::writeF32(float v) {
        uint32_t bits = std::bit_cast<uint32_t>(v);
        return writeU32(bits);
    }

    Expected<void> BinaryWriter::writeF64(double v) {
        uint64_t bits = std::bit_cast<uint64_t>(v);
        return writeU64(bits);
    }

    Expected<void> BinaryWriter::writeVarI32(int32_t v) {
        return writeVarU32(static_cast<uint32_t>(v));
    }

    Expected<void> BinaryWriter::writeVarI64(int64_t v) {
        return writeVarU64(static_cast<uint64_t>(v));
    }

    Expected<void> BinaryWriter::writeVarU32(uint32_t v) {
        constexpr auto seg = static_cast<uint32_t>(constants::SEGMENT_BITS);
        constexpr auto cont = static_cast<uint32_t>(constants::CONTINUE_BIT);

        while (true) {
            if ((v & ~seg) == 0) {
                return writeU8(static_cast<uint8_t>(v));
            }

            auto written = writeU8(static_cast<uint8_t>((v & seg) | cont));
            if (written.hasError()) return std::move(written).takeError();

            v >>= 7;
        }
    }

    Expected<void> BinaryWriter::writeVarU64(uint64_t v) {
        constexpr auto seg = static_cast<uint64_t>(constants::SEGMENT_BITS);
        constexpr auto cont = static_cast<uint64_t>(constants::CONTINUE_BIT);

        while (true) {
            if ((v & ~seg) == 0) {
                return writeU8(static_cast<uint8_t>(v));
            }

            auto written = writeU8(static_cast<uint8_t>((v & seg) | cont));
            if (written.hasError()) return std::move(written).takeError();

            v >>= 7;
        }
    }
}
