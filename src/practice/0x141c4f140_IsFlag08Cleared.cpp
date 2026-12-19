// src: reasoned - name inferred; byte shape from the original disassembly.
// Original (39B) is the unoptimized (cl141 /Od) bool-check shape:
//   home-store arg -> sub rsp,0x18 -> reload arg -> cmp field -> spill 0/1
//   byte temp to [rsp] -> movzx eax reload -> ret.
// /O2 collapses this to cmp/sete/ret (7B), so the original was built unoptimized.
// A plain `return field == 0;` at /Od emits a DWORD temp (c7 04 24); the original's
// BYTE temp (c6 04 24) needs a bool-typed result expression - the ternary below.
// (An explicit `bool r; if/else r=...; return r;` and an `unsigned char` return
//  compile byte-identically - see scratch probe.)
// Q8 evidence: byte MATCH at /Od /GS- (best_attempts.json).

struct ThingWithFlag8 { // Q5 debt: private layout, inferred from the one observed field
    int Pad00;          // 0x00
    int Pad04;          // 0x04
    int Flag08;         // 0x08 - the checked dword
};

// True when Flag08 is zero (original: cmp [rax+8],0; jne skips the true path).
bool IsFlag08Cleared(ThingWithFlag8* thing) {
    return thing->Flag08 == 0 ? true : false;
}