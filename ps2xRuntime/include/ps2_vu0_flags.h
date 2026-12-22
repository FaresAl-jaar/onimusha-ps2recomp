#ifndef PS2_VU0_FLAGS_H
#define PS2_VU0_FLAGS_H

#include <cstdint>
#include <immintrin.h>

// MAC and status flags of a VU0 macro mode FMAC result. The recompiler emits this only in functions that read
// the flags (CFC2 $vi16 / $vi17), because it would cost every other vector operation time.
// destMask: x = 8, y = 4, z = 2, w = 1, the order of the flags inside each MAC nibble.
template <typename Context>
inline void ps2_vu0_fmac_flags(Context *ctx, __m128 result, uint32_t destMask)
{
    const __m128i bits = _mm_castps_si128(result);
    const __m128i exponent = _mm_and_si128(bits, _mm_set1_epi32(0x7F800000));
    // movemask gives x in bit 0; reversing the lanes first gives x in bit 3 as in the MAC register.
    const __m128i zeroLanes = _mm_shuffle_epi32(_mm_cmpeq_epi32(exponent, _mm_setzero_si128()), _MM_SHUFFLE(0, 1, 2, 3));
    const __m128i signLanes = _mm_shuffle_epi32(bits, _MM_SHUFFLE(0, 1, 2, 3));
    const uint32_t zero = static_cast<uint32_t>(_mm_movemask_ps(_mm_castsi128_ps(zeroLanes))) & destMask;
    const uint32_t sign = static_cast<uint32_t>(_mm_movemask_ps(_mm_castsi128_ps(signLanes))) & destMask;
    ctx->vu0_mac_flags = zero | (sign << 4);
    const uint32_t now = (zero != 0u ? 1u : 0u) | (sign != 0u ? 2u : 0u);
    // Bits 0 to 3 show the last operation, bits 6 to 9 keep every occurrence until the game clears them.
    ctx->vu0_status = static_cast<uint16_t>((ctx->vu0_status & ~0xFu) | now | (now << 6));
}

#endif
