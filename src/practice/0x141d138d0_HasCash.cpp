// src: reasoned - bool accessor over qword field at this+0x08 (original.asm reads rcx as
// this pointer). Ghidra prototype "void FUN_141d138d0()" misses the parameter and the bool
// return; trust original.asm register use (Q9 fix).
//
// Q8: original is an unoptimized build - home store "mov [rsp+8],rcx" before the prologue,
// this spilled/reloaded via [rsp+0x20], and a materialized byte local at [rsp]. v141 /O2
// drops the home store (emits cmp/setne, ~13B); cl141 /Od reproduces all 40B.
// Q14: explicit if/else materialization of a named bool local (not "return x != 0") is
// intentional - it reproduces the original's branchy 1/0 stores into [rsp] instead of setne.

struct FShopRegister
{
    void* Unknown00;               // +0x00
    unsigned long long bHasCash;   // +0x08
};

bool ShopRegister_HasCash(const FShopRegister* Self)
{
    bool Result;
    if (Self->bHasCash != 0)
        Result = true;
    else
        Result = false;
    return Result;
}
