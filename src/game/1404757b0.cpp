// address: 0x1404757b0
// name: ABU_ManagerActor::GetAllUpgradeLines
// uses: TArray8ResizeTo = 0x1403092a0
// uses: FMemoryMove = 0x141e3e34a
#include "types/ABU_ManagerActor.h"

void TArray8ResizeTo(void* arr, int32 newNum, int32 oldMax);
void* FMemoryMove(void* dst, const void* src, uint64 size);

template <class T>
static inline void CopyArray(TArray<T>& dst, const TArray<T>& src)
{
    if (&dst != &src)
    {
        int32 oldMax = dst.Max;
        T* srcData = src.Data;
        int32 num = src.Num;
        dst.Num = num;
        if (num || oldMax)
        {
            TArray8ResizeTo(&dst, num, oldMax);
            FMemoryMove(dst.Data, srcData, (uint64)num * 8);
        }
        else
            dst.Max = num;
    }
}

void ABU_ManagerActor::GetAllUpgradeLines(TArray<ABU_UpgradeLineActor*>& lines)
{
    CopyArray(lines, UpgradeLines);
}
