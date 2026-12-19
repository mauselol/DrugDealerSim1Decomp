// src: reasoned 0x1402d6940 - iterate 0..Count and invoke vtable slot +0x48
// with (Self, Index) on each element.

struct FObject;

typedef void (*FIndexedVirtFn)(FObject* Self, unsigned int Index);

struct FObject {
    FIndexedVirtFn* VTable;      // +0x00
    char Pad08[0x48 - 0x08];     // +0x08 unknown
    unsigned int Count;         // +0x48
};

void CallIndexedSlotForEach(FObject* Self) {
    for (unsigned int Index = 0; Index < Self->Count; ++Index) {
        Self->VTable[0x48 / 8](Self, Index);
    }
}
