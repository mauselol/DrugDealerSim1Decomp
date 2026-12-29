// address: 0x14045dfd0
// name: AAS_MDMA_Constructor
// uses: AActiveSubstance_Constructor = 0x14045e5d0
// uses: FNameConstruct = 0x1405b4190
// uses: Unknown_141192150 = 0x141192150
// uses: VTable_141fa1968 = 0x141fa1968
#include "types/AAS_MDMA.h"
#include "types/AActiveSubstance.h"
#include "core.h"

// Initializes an AAS_MDMA: runs AActiveSubstance_Constructor(this), sets innerIndex = 5, installs the
// pointer at 0x141fa1968 at offset 0, builds substanceName = FName("MDMA") via
// FNameConstruct(findType = 1), clears the flags byte at offset 0x34, then runs
// Unknown_141192150(this, 0) and returns this. Evidence for the class: the stored name
// string "MDMA" matches the AAS_MDMA header in src\include\types. Proven by the "MDMA" name string in the
// constructor body.
FName* FNameConstruct(FName*, const wchar_t*, int32);
AActiveSubstance* AActiveSubstance_Constructor(AActiveSubstance* self);
void Unknown_141192150(void* obj, uint8 flag);
extern void* VTable_141fa1968[];

AAS_MDMA* AAS_MDMA_Constructor(AAS_MDMA* aThis)
{
    // The headers do not model inheritance: AAS_MDMA has exactly the fields of its Unreal parent.
    AActiveSubstance_Constructor(reinterpret_cast<AActiveSubstance*>(aThis));
    void* vtbl = VTable_141fa1968;   // offset 0: vtable/global pointer (unknown name)
    aThis->innerIndex = 5;
    *(void**)aThis = vtbl;
    FName localName;
    aThis->substanceName = *FNameConstruct(&localName, L"MDMA", 1);
    *(uint8*)((uint8*)aThis + 0x34) &= 0xf9;   // offset 0x34: flags byte (no known field)
    Unknown_141192150(aThis, 0);
    return aThis;
}
