// Function: ZeroDwords  VA: 0x141b46740  size: 24  class: unknown (native helper)
// src: reasoned (disassembly: when the unsigned count is non-zero, clears that many 32-bit words at Data to zero and returns)
// Status: verified (byte-identical recompile with MSVC v141 cl 19.16.27054 /O2 /GS-)
// Original behaviour: clears Count 32-bit words at Data to zero.
//
// Byte match: yes (flags: /O2, unsigned loop count)

#include <cstring>

namespace dds_practice {

void ZeroDwords(void* Data, unsigned int Count)
{
    if (Count != 0)
    {
        unsigned int* P = (unsigned int*)Data;
        for (unsigned int i = 0; i != Count; ++i)
            P[i] = 0;
    }
}

}  // namespace dds_practice
