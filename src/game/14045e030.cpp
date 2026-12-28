// address: 0x14045e030
// name: Unknown_14045e030
// uses: sub_14045e5d0 = 0x14045e5d0
// uses: FNameConstruct = 0x1405b4190
// uses: Unknown_141192150 = 0x141192150
// uses: VTable_141fa1968 = 0x141fa1968
#include "types/AAS_Metaamfetamina.h"
#include "types/AActiveSubstance.h"
#include "core.h"

// Initializes an AAS_Metaamfetamina (innerIndex = 4). Class evidence: the stored name string "Metaamfetamina" matches the
// AAS_Metaamfetamina header in src\include\types. No function name is known, so it stays Unknown_.
FName* FNameConstruct(FName*, const wchar_t*, int32);
AActiveSubstance* sub_14045e5d0(AActiveSubstance* self);
extern void Unknown_141192150(AAS_Metaamfetamina*, int32);
extern char VTable_141fa1968;   // data (vtable/global) at 0x141fa1968

AAS_Metaamfetamina* Unknown_14045e030(AAS_Metaamfetamina* aThis)
{
    // The headers do not model inheritance: AAS_Metaamfetamina has exactly the fields of its Unreal parent.
    sub_14045e5d0(reinterpret_cast<AActiveSubstance*>(aThis));
    void* vtbl = &VTable_141fa1968;   // offset 0: vtable/global pointer (unknown name)
    aThis->innerIndex = 4;
    *(void**)aThis = vtbl;
    FName localName;
    aThis->substanceName = *FNameConstruct(&localName, L"Metaamfetamina", 1);
    *(uint8*)((uint8*)aThis + 0x34) &= 0xf9;   // offset 0x34: flags byte (no known field)
    Unknown_141192150(aThis, 0);
    return aThis;
}
