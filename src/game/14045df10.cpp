// address: 0x14045df10
// name: Unknown_14045df10
// uses: sub_14045e5d0 = 0x14045e5d0
// uses: FNameConstruct = 0x1405b4190
// uses: Unknown_141192150 = 0x141192150
// uses: VTable_141fa1968 = 0x141fa1968
#include "types/AAS_Diamorfina.h"
#include "core.h"

// Initializes an AAS_Diamorfina (innerIndex = 10). Class evidence: the stored name string "Diamorfina" matches the
// AAS_Diamorfina header in src\include\types. No function name is known, so it stays Unknown_.
FName* FNameConstruct(FName*, const wchar_t*, int32);
extern void sub_14045e5d0(AAS_Diamorfina*);
extern void Unknown_141192150(AAS_Diamorfina*, int32);
extern char VTable_141fa1968;   // data (vtable/global) at 0x141fa1968

AAS_Diamorfina* Unknown_14045df10(AAS_Diamorfina* aThis)
{
    sub_14045e5d0(aThis);
    void* vtbl = &VTable_141fa1968;   // offset 0: vtable/global pointer (unknown name)
    aThis->innerIndex = 10;
    *(void**)aThis = vtbl;
    FName localName;
    aThis->substanceName = *FNameConstruct(&localName, L"Diamorfina", 1);
    *(uint8*)((uint8*)aThis + 0x34) &= 0xf9;   // offset 0x34: flags byte (no known field)
    Unknown_141192150(aThis, 0);
    return aThis;
}
