#include <cassert>
#include <cstdint>
#include <cstring>
#include <iostream>
#include <limits>

using byte = uint8_t;
#define DEBUG_START
#define DEBUG_END
struct c_OutputCommon
{
    byte* pOutputBuffer = nullptr;
    uint32_t OutputBufferSize = 0;
    void WriteChannelData(uint32_t, uint32_t, byte*);
    void ReadChannelData(uint32_t, uint32_t, byte*);
};
#include "output_common_methods.inc"

int main()
{
    byte buffer[4] = {1, 2, 3, 4};
    byte data[4] = {5, 6, 7, 8};
    c_OutputCommon output{buffer, 4};
    output.WriteChannelData(2, 2, data);
    assert(buffer[0] == 1 && buffer[1] == 2 && buffer[2] == 5 && buffer[3] == 6);
    output.ReadChannelData(3, 1, data);
    assert(data[0] == 6);
    const auto maximum = std::numeric_limits<uint32_t>::max();
    for (auto start : {0U, 3U, 4U, 5U, maximum})
    {
        for (auto count : {0U, 1U, 4U, maximum})
        {
            std::memset(buffer, 0x55, sizeof(buffer));
            std::memset(data, 0xaa, sizeof(data));
            output.WriteChannelData(start, count, data);
            const bool valid = start <= 4 && count <= 4 - start;
            for (unsigned i = 0; i < 4; ++i)
                assert(buffer[i] == (valid && i >= start && i - start < count ? 0xaa : 0x55));
            std::memset(buffer, 0x55, sizeof(buffer));
            output.ReadChannelData(start, count, data);
            for (unsigned i = 0; i < 4; ++i)
                assert(data[i] == (valid && i < count ? 0x55 : 0xaa));
        }
    }
    output.ReadChannelData(0, 1, nullptr);
    output.WriteChannelData(0, 1, nullptr);
    output.pOutputBuffer = nullptr;
    output.ReadChannelData(0, 1, data);
    output.WriteChannelData(0, 1, data);
    std::cout << "PASS: output buffer boundaries, integer overflow, zero-length and null-buffer handling\n";
}
