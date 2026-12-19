// src: reasoned 0x1402e4440 - identity/short-circuit predicate: true when
// Other is Self or Self's child, else the child's vtable slot +0xb8 result.

struct FChild;

typedef bool (*FChildVirtFn)(FChild* Self);

struct FChild {
    FChildVirtFn* VTable;  // +0x00
};

struct FSelf {
    char Pad00[0x90];  // +0x00 unknown
    FChild* Child;     // +0x90
};

bool IsSelfOrChildVirtual(FSelf* Self, void* Other) {
    if (Other == Self) return true;
    FChild* Child = Self->Child;
    if (Other == Child) return true;
    if (Child->VTable[0xb8 / 8](Child)) return true;
    return false;
}
