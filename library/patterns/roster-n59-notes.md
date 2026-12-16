# Roster-N59 notes (12 functions, all 18 bytes)

Slice: 0x1402a0390, 0x1403689a0, 0x140369160, 0x140369300, 0x14036e190,
0x1404045b0, 0x1404794b0, 0x1404bbdc0, 0x1404e5cf0, 0x1405abad0,
0x1407176b0, 0x140745960. 2 byte MATCH, 10 SEMANTIC (in-image differential 8/8).

## Shapes
- Conditional copy (0x1402a0390): `if (Src->Type == 7) *Dst = Src->Value; return; *Dst = 0;`
  byte-MATCHES at cl141 /O2 (cmp/jne, mov eax,[rcx+8], mov [rdx],eax, ret / mov [rdx],0, ret).
- Reset value (0x1407176b0): `Self->Value = v; Self->Ptr8 = nullptr; Self->Byte16 = 0; return Self;`
  byte-MATCHES (plain nullptr store emits the 8-byte imm store `48c74108 00000000`).
- Call-frame one-arg wrappers (0x1403689a0/0x140369160/0x140369300/0x14036e190 load
  `[rcx+0x28]`; 0x1404045b0/0x1404bbdc0 `add rcx,8` to embedded): orig is
  `sub rsp,0x28; (load/adjust); call; add rsp,0x28; ret`. cl141 collapses to a 9B tail-jmp
  at /O2; /O1 and /Ox also tail-jmp, /Os and /Od add a home store, and a variadic callee
  declaration still tail-jmps. Verified SEMANTIC by in-image stop-at-callee differential
  (fresh Uc, candidate jmp rel32 patched to the original callee): rcx/rdx/r8/r9/rax/xmm0
  equal and buffer unchanged 8/8, with rsp_delta orig-minus-cand = -0x30 inherent.
  Stock oracle crashes inside the callees (plain and --seed-args), except 0x1404045b0
  plain completes (writes at buffer offset 24..27).
- Relocation-only frames (identical-in-order all instructions, first_diff at disp32):
  0x1404794b0 call getter then `mov rax,[rax+0x30]` (first_diff 0x5; stop-at-callee 8/8
  including rsp); 0x1404e5cf0 call then tail-jmp (first_diff 0x5; differential with the
  first callee entry patched to `ret` captures both callee entries 8/8);
  0x1405abad0 lea vtable 0x14201b3e0 (first_diff 0x3; full-run rax=BUF, full buffer equal);
  0x140745960 global cmovg at 0x142b87050 (first_diff 0x2; initial global value 1000000,
  differential presets the global to 100+case over values -5..INT_MAX).
- Verifier: `semantic_diff.py` in the roster-N59 workspace (maps the real PE, unique
  scratch slot per function at 0x138000000+idx*0x1000 so rel32 fits +-2GiB, fresh Uc per run).
