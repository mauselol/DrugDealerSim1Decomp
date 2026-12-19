// src: reasoned 0x140459b90
// Original size: 42 bytes
// Evidence (original.asm): lock xadd dword [rcx+8], -1; sub ebx,1; if the new
// count is zero and this is non-null -> call [vptr+0x28] with edx=1; return the
// new count. Intrusive ref-count Release() with a virtual Destroy(int) at slot 5.
//
// Q8 flag evidence: the original is the SIZE-optimized form. v141 /O2 emits the
// 5-byte `mov ebx,-1` (44-byte function, 37 diff bytes), while /O1 /GS- and
// /Os /GS- emit the 3-byte `or ebx,-1` and reproduce all 42 bytes exactly.
// /O1 was probed because /O2 keeps `mov` (dependency-breaking) where the
// original uses the shorter `or` idiom - a size/speed tradeoff, not a source
// difference. No /O2 source spelling was found to force `or` (probe.cpp in
// scratch tested 10 spellings: ExchangeAdd with -1/~0/0xFFFFFFFF/-1L/compound,
// InterlockedDecrement - all emit `mov`).

#include <intrin.h>

typedef long AtomicCount;

struct FRefCounted {
    virtual void OnAcquire() {}
    virtual void OnRelease() {}
    virtual void Flush() {}
    virtual void Reset() {}
    virtual void Unlink() {}
    virtual void Destroy(int Flags) {}
    AtomicCount RefCount;
    int Release();
};

int FRefCounted::Release() {
    int NewCount = _InterlockedDecrement(&RefCount);
    if (NewCount == 0 && this != nullptr)
        Destroy(1);
    return NewCount;
}
