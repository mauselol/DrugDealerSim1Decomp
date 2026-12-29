// address: 0x14047e360
// name: ABU_ManagerActor_LogUnseenData
// uses: FMemoryFree = 0x1404ec100
#include "types/ABU_ManagerActor.h"
#include "core.h"

extern void FMemoryFree(void*);

// Called from ABU_ManagerActor::execLogUnseenData, which passes its own `this` in rcx
// (unused by the body) and an object in rdx. The object holds a Data pointer at +8 and
// a Num count at +0x10; each element is 0x18 bytes with a pointer at +0. This frees
// every element's pointer, then frees the Data buffer. No known class owns this layout,
// so the object type is local.
struct Unknown_14047e360_Elem {
    void* field_0;       // 0x0: pointer freed for each element
    uint8 unknown_8[0x10]; // 0x8
};

struct Unknown_14047e360_Obj {
    uint8 unknown_0[8];             // 0x0
    Unknown_14047e360_Elem* Data;   // 0x8
    int32 Num;                      // 0x10
};

void ABU_ManagerActor_LogUnseenData(ABU_ManagerActor* aThis, Unknown_14047e360_Obj* aObj)
{
    int32 count = aObj->Num;
    Unknown_14047e360_Elem* elem = aObj->Data;
    while (count != 0) {
        void* p = elem->field_0;
        if (p)
            FMemoryFree(p);
        ++elem;
        --count;
    }
    if (aObj->Data)
        FMemoryFree(aObj->Data);
}
