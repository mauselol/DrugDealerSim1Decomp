// src: reasoned 0x141bc5460
// Original size: 34 bytes; Flags: /O2 /GS- (accept_also /O2 /GS- /Gs0)
//
// Byte evidence: this function has an unoptimized (home-store) prologue -
//   mov [rsp+8],ecx ; sub rsp,0x18 ; cmp [rsp+0x20],0 ; jg ...
// - and materializes its 1-byte result in a stack temp (mov byte [rsp],imm ;
// movzx eax,byte [rsp]). MSVC v141 reproduces those 34 bytes exactly at /Od
// with this source (probe MATCH at cl141 /Od); at /O2 the same source folds to
// `test ecx,ecx ; setle al ; ret` (6 bytes), so the original was built
// unoptimized. The `jg` skips the 0-store, i.e. the result is 1 when value<=0.
// Q8: /Od flag probe justified by the home-store + byte-temp evidence above.
// Q14: 1-byte return type (char) is required - a bool return makes /Od emit
//      dword stores (c7 04 24 ...) instead of the original's byte stores.

char IsNonPositive(int value) {
    return value <= 0;
}
