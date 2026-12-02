#include "emulator/spu2/iop_spu2.h"

#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <vector>

namespace spu = ps2x::iop::spu2;

static bool checkVoice(int blocks, int voices, bool loop, bool negative)
{
    spu::reset();
    std::vector<int16_t> output;
    spu::set_sink([&](const int16_t *samples, size_t frames) {
        for (size_t i = 0; i < frames; ++i)
            output.push_back(samples[2 * i]);
    });
    constexpr unsigned source = 0x3000;
    for (int i = 0; i < blocks; ++i)
    {
        uint16_t *block = spu::ram() + source + i * 8;
        block[0] = (i == blocks - 1 ? (loop ? 3u : 1u) : 0u) << 8;
        std::fill_n(block + 1, 7, negative ? 0x9999u : 0x7777u);
    }
    for (int i = 0; i < voices; ++i)
    {
        spu::write(i * 16, 0x3fff, 2);
        spu::write(i * 16 + 2, 0x3fff, 2);
        spu::write(i * 16 + 4, 0x1000, 2);
        spu::write(i * 16 + 6, 0x000f, 2);
        spu::write(i * 16 + 8, 0x1fc0, 2);
        spu::write(0x1c2 + i * 12, source, 2);
        spu::write(0x1c6 + i * 12, source, 2);
    }
    spu::write(0x1a0, (1u << voices) - 1u, 2);
    spu::advanceTo(96u * 768u);
    spu::set_sink({});
    if (output.size() != 96u || !(spu::read(0x340, 2) & 1u)) return false;
    const size_t audible = loop ? output.size() : blocks * 28u;
    for (size_t i = 0; i < audible; ++i)
        if (negative ? output[i] >= 0 : output[i] <= 0) return false;
    if (voices == 4 && output[12] != (negative ? -32768 : 32767)) return false;
    return std::all_of(output.begin() + audible, output.end(), [](int16_t sample) { return sample == 0; });
}

int main()
{
    for (bool loop : {false, true})
        for (int blocks : {1, 2})
            for (int voices : {1, 4})
                for (bool negative : {false, true})
                    if (!checkVoice(blocks, voices, loop, negative))
                    {
                        std::fprintf(stderr, "Voice mismatch for blocks=%d voices=%d loop=%d negative=%d\n",
                                     blocks, voices, loop, negative);
                        return 1;
                    }
}
