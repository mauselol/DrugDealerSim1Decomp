// address: 0x14045e090
// name: AAS_Piperydyna_Constructor
// uses: AActiveSubstance_Constructor = 0x14045e5d0
// uses: FNameConstruct = 0x1405b4190
// uses: Unknown_141192150 = 0x141192150
// uses: VTable_141fa1968 = 0x141fa1968
#include "types/AAS_Piperydyna.h"
#include "types/AActiveSubstance.h"
#include "core.h"

// Initializes an AAS_Piperydyna (innerIndex = 11). Class evidence: the stored name string "Piperydyna" matches the
// AAS_Piperydyna header in src\include\types. Proven by the "Piperydyna" name string in the constructor body.
FName* FNameConstruct(FName*, const wchar_t*, int32);
AActiveSubstance* AActiveSubstance_Constructor(AActiveSubstance* self);
void Unknown_141192150(void* obj, uint8 flag);
extern void* VTable_141fa1968[];

AAS_Piperydyna* AAS_Piperydyna_Constructor(AAS_Piperydyna* aThis)
{
    // The headers do not model inheritance: AAS_Piperydyna has exactly the fields of its Unreal parent.
    AActiveSubstance_Constructor(reinterpret_cast<AActiveSubstance*>(aThis));
    void* vtbl = VTable_141fa1968;   // offset 0: vtable/global pointer (unknown name)
    aThis->innerIndex = 11;
    *(void**)aThis = vtbl;
    FName localName;
    aThis->substanceName = *FNameConstruct(&localName, L"Piperydyna", 1);
    *(uint8*)((uint8*)aThis + 0x34) &= 0xf9;   // offset 0x34: flags byte (no known field)
    Unknown_141192150(aThis, 0);
    return aThis;
}
