// src: reasoned - name inferred; byte shape from the original disassembly.
// Original (40B) is the unoptimized (cl141 /Od) bool-check shape:
//   home-store arg -> sub rsp,0x18 -> reload arg -> cmp qword field -> spill 0/1
//   byte temp to [rsp] -> movzx eax reload -> ret.
// /O2 collapses this to cmp/setne/ret (~7B), so the original was built unoptimized.
// A plain `return field != 0;` at /Od emits a DWORD temp (c7 04 24); the original's
// BYTE temp (c6 04 24) needs a bool-typed result expression - the ternary below.
// Q8 evidence: byte MATCH at /Od /GS- (best_attempts.json).

struct ThingWithField18 { // Q5 debt: private layout, inferred from the one observed field
    char Pad00[0x18];     // 0x00-0x17
    void* Field18;        // 0x18 - the checked qword (pointer null-check shape)
};

// True when Field18 is non-null (original: cmp qword [rax+0x18],0; je skips true path).
bool IsField18Set(ThingWithField18* thing) {
    return thing->Field18 != nullptr ? true : false;
}