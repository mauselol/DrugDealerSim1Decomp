// Function: TryClearZero  VA: 0x141bcb410  size: 33  class: unknown (native helper)
// src: reasoned (disassembly: atomic compare-and-exchange of zero against the dword at Target; unoptimized home-store form)
// Status: verified (byte-identical recompile with MSVC v141 cl 19.16.27054 /Od /GS-)
// Original behaviour: atomically compares the dword at Target with zero and stores zero; returns the old value.
//
// Byte match: yes (flags: /Od, original built unoptimized)

#include <intrin.h>

namespace dds_practice {

int TryClearZero(long* Target)
{
    return (int)_InterlockedCompareExchange(Target, 0, 0);
}

}  // namespace dds_practice
