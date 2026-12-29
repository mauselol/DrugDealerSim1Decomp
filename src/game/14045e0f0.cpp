// address: 0x14045e0f0
// name: AAS_Psylocybina_Constructor
// uses: AActiveSubstance_Constructor = 0x14045e5d0
// uses: FNameConstruct = 0x1405b4190
// uses: Unknown_141192150 = 0x141192150
// uses: VTable_141fa1968 = 0x141fa1968
#include "types/AAS_Psylocybina.h"
#include "types/AActiveSubstance.h"
#include "core.h"

// Initializes an AAS_Psylocybina: runs AActiveSubstance_Constructor(this), sets innerIndex = 8, installs the
// pointer at 0x141fa1968 at offset 0, builds substanceName = FName("Psylocybina") via
// FNameConstruct(findType = 1), clears the flags byte at offset 0x34, then runs
// Unknown_141192150(this, 0) and returns this. Proven by the "Psylocybina" name string in
// the constructor body; matches the AAS_Psylocybina header.
FName* FNameConstruct(FName*, const wchar_t*, int32);
AActiveSubstance* AActiveSubstance_Constructor(AActiveSubstance* self);
void Unknown_141192150(void* obj, uint8 flag);
extern void* VTable_141fa1968[];

AAS_Psylocybina* AAS_Psylocybina_Constructor(AAS_Psylocybina* aThis)
{
    // The headers do not model inheritance: AAS_Psylocybina has exactly the fields of its Unreal parent.
    AActiveSubstance_Constructor(reinterpret_cast<AActiveSubstance*>(aThis));
    void* vtbl = VTable_141fa1968;   // offset 0: vtable/global pointer (unknown name)
    aThis->innerIndex = 8;
    *(void**)aThis = vtbl;
    FName localName;
    aThis->substanceName = *FNameConstruct(&localName, L"Psylocybina", 1);
    *(uint8*)((uint8*)aThis + 0x34) &= 0xf9;   // offset 0x34: flags byte (no known field)
    Unknown_141192150(aThis, 0);
    return aThis;
}
