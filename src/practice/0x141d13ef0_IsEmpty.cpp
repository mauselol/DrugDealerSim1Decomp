// src: reasoned - bool accessor over dword field at this+0x38 (original.asm reads rcx as
// this pointer; dword compare width). Ghidra prototype "void FUN_141d13ef0()" misses the
// parameter and the bool return; trust original.asm register use (Q9 fix).
//
// Q8: original is an unoptimized build - home store "mov [rsp+8],rcx" before the prologue,
// this spilled/reloaded via [rsp+0x20], and a materialized byte local at [rsp]. v141 /O2
// drops the home store (emits cmp/setne, ~13B); cl141 /Od reproduces all 39B.
// Q14: explicit if/else materialization of a named bool local (not "return x == 0") is
// intentional - it reproduces the original's branchy 1/0 stores into [rsp] instead of sete.

struct FStashSlot
{
    unsigned char Unknown00[0x38]; // +0x00 .. +0x37
    unsigned int NumItems;         // +0x38
};

bool StashSlot_IsEmpty(const FStashSlot* Self)
{
    bool Result;
    if (Self->NumItems == 0)
        Result = true;
    else
        Result = false;
    return Result;
}
