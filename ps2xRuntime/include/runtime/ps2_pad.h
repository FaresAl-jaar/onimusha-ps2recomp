#ifndef PS2_PAD_H
#define PS2_PAD_H

#include <array>
#include <mutex>
#include <cstddef>
#include <cstdint>

class PSPadBackend
{
public:
    PSPadBackend() = default;
    ~PSPadBackend() = default;

    // Sample raylib devices on the window thread and publish one complete pad report.
    void pollHostInput();
    bool readState(int port, int slot, uint8_t *data, size_t size);
private:
    std::mutex m_mutex;
    std::array<uint8_t, 6> m_sample{0xff, 0xff, 128, 128, 128, 128};
};

#endif
