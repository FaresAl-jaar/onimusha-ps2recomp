#include "runtime/ps2_pad.h"
#include "ps2_host_input.h"

#include <cstring>

void PSPadBackend::pollHostInput()
{
    uint16_t buttons = 0xffffu;
    uint8_t lx = 128, ly = 128, rx = 128, ry = 128;
    ps2xApplyHostInput(buttons, lx, ly, rx, ry, true);
    const std::lock_guard lock(m_mutex);
    m_sample = {static_cast<uint8_t>(buttons), static_cast<uint8_t>(buttons >> 8), rx, ry, lx, ly};
}

bool PSPadBackend::readState(int /*port*/, int /*slot*/, uint8_t *data, size_t size)
{
    if (!data || size < 32)
        return false;
    std::memset(data, 0, 32);
    data[0] = 0x01;
    data[1] = 0x73;
    const std::lock_guard lock(m_mutex);
    std::memcpy(data + 2, m_sample.data(), m_sample.size());
    return true;
}
