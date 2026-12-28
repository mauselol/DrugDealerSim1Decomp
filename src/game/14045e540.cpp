// address: 0x14045e540
// name: Unknown_14045e540
// uses: sub_14045e5d0 = 0x14045e5d0
// uses: FNameConstruct = 0x1405b4190
// uses: Unknown_141192150 = 0x141192150
// uses: VTable_141fa1968 = 0x141fa1968
#include "types/AAS_Tryptamina.h"
#include "core.h"

// Initializes an AAS_Tryptamina (innerIndex = 7). Class evidence: the stored name string "Tryptamina" matches the
// AAS_Tryptamina header in src\include\types. No function name is known, so it stays Unknown_.
FName* FNameConstruct(FName*, const wchar_t*, int32);
extern void sub_14045e5d0(AAS_Tryptamina*);
extern void Unknown_141192150(AAS_Tryptamina*, int32);
extern char VTable_141fa1968;   // data (vtable/global) at 0x141fa1968

AAS_Tryptamina* Unknown_14045e540(AAS_Tryptamina* aThis)
{
    sub_14045e5d0(aThis);
    void* vtbl = &VTable_141fa1968;   // offset 0: vtable/global pointer (unknown name)
    aThis->innerIndex = 7;
    *(void**)aThis = vtbl;
    FName localName;
    aThis->substanceName = *FNameConstruct(&localName, L"Tryptamina", 1);
    *(uint8*)((uint8*)aThis + 0x34) &= 0xf9;   // offset 0x34: flags byte (no known field)
    Unknown_141192150(aThis, 0);
    return aThis;
}
