// src: reasoned 0x14040bb70
// Byte-exact at MSVC v141 /Od /GS- (55 bytes). This region of the binary is an
// unoptimized build: the parameter home stores (mov [rsp+8],rcx then
// mov [rsp+0x10],rdx) and the reload-after-sub-rsp are the /Od signature.
// Flag evidence: the same source at /O2 collapses to 8 bytes
// (cmp [rcx+8],rdx; sete al; ret) because the home stores are dropped, so /O2
// cannot reproduce the original. /Od /GS- reproduces it byte-for-byte.
struct FObjectView {
    void* VTable;   // +0x00 (placeholder; this function never reads it)
    void* Field08;  // +0x08
};

// Returns 1 when Self->Field08 == Other, otherwise 0.
// Q14: the int local plus explicit branches are byte-driven shaping. They
// reproduce the original's dword result store (mov [rsp],1 / mov [rsp],0) and
// zero-extended byte return (movzx eax, byte [rsp]). A direct
// `return Field08 == Other` emits a byte store instead (49 bytes), and a bool
// return type emits `cmp dword,0` (74 bytes); only this form matches.
unsigned char Field08Equals(const FObjectView* Self, void* Other) {
    int Result;
    if (Self->Field08 == Other)
        Result = 1;
    else
        Result = 0;
    return Result;
}
