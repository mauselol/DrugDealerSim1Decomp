// address: 0x1404991c0
// name: Unknown_1404991c0
#include "core.h"

float Unknown_1404991c0(int32 start, int32 end, int32 value)
{
    if (start > end)
        return 1.0f - Unknown_1404991c0(end, start, value);
    if (value <= start)
        return 0.0f;
    if (value >= end)
        return 1.0f;
    return (float)(value - start) / (float)(end - start);
}
