// src: reasoned 0x1402d1b40 - compound activation predicate: source count > 1,
// target has a child, the child's vtable slot +0x20 approves, target value > 0.

struct FChild;

typedef bool (*FChildVirtFn)(FChild* Self);

struct FChild {
    FChildVirtFn* VTable;  // +0x00
};

struct FSource {
    char Pad00[0x08];  // +0x00 unknown
    int Count;         // +0x08
};

struct FTarget {
    char Pad00[0x10];   // +0x00 unknown
    FChild* Child;      // +0x10
    char Pad18[0x38 - 0x18];  // +0x18 unknown
    int Value;          // +0x38
};

bool CanActivate(void* Unused, const FSource* Source, FTarget* Target) {
    return Source->Count > 1
        && Target->Child != nullptr
        && Target->Child->VTable[0x20 / 8](Target->Child)
        && Target->Value > 0;
}
