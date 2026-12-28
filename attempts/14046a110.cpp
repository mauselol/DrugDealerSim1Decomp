// address: 0x14046a110
// name: Unknown_14046a110_Type::Unknown_14046a110
// attempt: 359 of 370 bytes right, 66 of 77 instructions match
// uses: Unknown_141178e40 = 0x141178e40
// uses: Unknown_14045cc30 = 0x14045cc30
// uses: Unknown_140467850 = 0x140467850
// uses: Unknown_141300e80 = 0x141300e80
// uses: Unknown_14046a110_Spline::Unknown_1412fd2a0 = 0x1412fd2a0
// uses: Unknown_14046a110_Spline::Unknown_1412ff480 = 0x1412ff480
// uses: Unknown_14046a110_Spline::Unknown_1412fe670 = 0x1412fe670
// uses: Unknown_14046a110_Type::Unknown_140499390 = 0x140499390
// uses: FMemoryFree = 0x1404ec100
#include "core.h"

namespace
{
struct alignas(16) FQuat4
{
    float X, Y, Z, W; FQuat4() {}
};
}

namespace
{
struct FVec3 { float X, Y, Z; FVec3() {} };
}

struct Unknown_14046a110_Spline
{
    FVec3* Unknown_1412fd2a0(FVec3* out, int32 point, int32 space) noexcept;
    FVec3* Unknown_1412ff480(FVec3* out, int32 point, int32 space) noexcept;
    FQuat4* Unknown_1412fe670(FQuat4* out, float distance, int32 space) noexcept;
};

void Unknown_141178e40(void* context) noexcept;
void Unknown_14045cc30(void* component, TArray<Unknown_14046a110_Spline*>* out, bool all) noexcept;
void Unknown_140467850(void* dest, const void* source) noexcept;
float Unknown_141300e80(void* curves) noexcept;
void FMemoryFree(void* ptr);

struct Unknown_14046a110_Type
{
    uint8 unknown_0[0x380];
    void* component;                                            // 0x380
    uint8 unknown_388[0x18];
    float divisor;                                              // 0x3a0
    uint8 unknown_3a4[0x28];
    float ratio;                                                // 0x3cc
    uint8 unknown_3d0[0x4e60];
    int64 unknown_5230;
    Unknown_14046a110_Spline* spline;                           // 0x5238
    uint8 curves[0x60];                                         // 0x5240
    uint8 ready;                                                // 0x52a0
    float length;                                               // 0x52a4
    uint8 unknown_52a8[0x58];
    FVec3 first;                                              // 0x5300
    FVec3 second;                                             // 0x530c
    uint8 unknown_5318[0x8];
    FQuat4 rotation;                                            // 0x5320

    void Unknown_14046a110();
    void Unknown_140499390() noexcept;
};

void Unknown_14046a110_Type::Unknown_14046a110()
{
    Unknown_141178e40(this);
    ready = 0;
    length = 0.0f;
    unknown_5230 = 0;
    if (!component)
        return;
    Unknown_14046a110_Spline** data;
    int64 count;
    {
        TArray<Unknown_14046a110_Spline*> list;
        list.Data = 0;
        list.Num = 0;
        list.Max = 0;
        Unknown_14045cc30(component, &list, false);
        count = list.Num;
        data = list.Data;
    }
    for (int64 i = 0; i < count; ++i)
    {
        Unknown_14046a110_Spline* found = data[i];
        if (found)
        {
            spline = found;
            Unknown_140467850(curves, (uint8*)found + 0x558);
            length = Unknown_141300e80(curves);
            ratio = length / divisor;
            {
                FVec3 out;
                first = *spline->Unknown_1412fd2a0(&out, 0, 1);
            }
            {
                FVec3 out;
                second = *spline->Unknown_1412ff480(&out, 0, 1);
            }
            {
                FQuat4 out;
                rotation = *spline->Unknown_1412fe670(&out, 0.0f, 1);
            }
            ready = 1;
            break;
        }
    }
    if (ready == 1)
        Unknown_140499390();
    if (data)
        FMemoryFree(data);
}
