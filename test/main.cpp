// Copyright 2026 JesusTouchMe

#include <Protocol/channels/memory.h>
#include <Protocol/binary.h>

#include <cassert>

int main() {
    protocol::MemoryChannel channel(16 * 1024);
    protocol::ChannelBuffer readBuffer(channel, 4096);
    protocol::ChannelWriter writeBuffer(channel, 4096);

    protocol::BinaryReader br(readBuffer);
    protocol::BinaryWriter bw(writeBuffer);

    assert(!bw.writeU8(0xAB).hasError());
    assert(!bw.writeU16(0xCDEF).hasError());
    assert(!bw.writeU32(0x01234567u).hasError());
    assert(!bw.writeU64(0x0123456789ABCDEFull).hasError());

    assert(!bw.writeS8(-5).hasError());
    assert(!bw.writeS16(-1234).hasError());
    assert(!bw.writeS32(-12345678).hasError());
    assert(!bw.writeS64(-1234567890123ll).hasError());

    float f = 123.25f;
    double g = -0.125;

    assert(!bw.writeF32(f).hasError());
    assert(!bw.writeF64(g).hasError());

    assert(!writeBuffer.flush().hasError());

    auto u8 = br.readU8();  assert(u8.hasValue() && u8.value() == 0xAB);
    auto u16 = br.readU16(); assert(u16.hasValue() && u16.value() == 0xCDEF);
    auto u32 = br.readU32(); assert(u32.hasValue() && u32.value() == 0x01234567u);
    auto u64 = br.readU64(); assert(u64.hasValue() && u64.value() == 0x0123456789ABCDEFull);

    auto s8 = br.readI8();  assert(s8.hasValue() && s8.value() == -5);
    auto s16 = br.readI16(); assert(s16.hasValue() && s16.value() == -1234);
    auto s32 = br.readI32(); assert(s32.hasValue() && s32.value() == -12345678);
    auto s64 = br.readI64(); assert(s64.hasValue() && s64.value() == -1234567890123ll);

    auto rf = br.readF32(); assert(rf.hasValue());
    auto rg = br.readF64(); assert(rg.hasValue());

    assert(std::bit_cast<uint32_t>(rf.value()) == std::bit_cast<uint32_t>(f));
    assert(std::bit_cast<uint64_t>(rg.value()) == std::bit_cast<uint64_t>(g));

    return 0;
}