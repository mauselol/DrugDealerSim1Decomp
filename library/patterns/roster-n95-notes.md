# Roster-N95 notes (12 functions, 21-22 bytes)

Slice: 0x1400dea70..0x141e53560. Result: 7 byte MATCH at cl141 (4 /O2,
3 /Od home-store), 5 SEMANTIC (2 relocation-only ICU dtors, 1 relocation-only
call+global-double, 2 disclosed codegen-collapse cases) - all differentials 8/8.

## Byte-MATCH forms observed
- **/Od home-store stubs** 0x141d576f0 (return 0.0: `double F(void*,double,double)`)
  and 0x141d584b0 (empty 4-arg void): exact at /Od only; /O2 drops the home
  stores (4B / ret 0). Same family as the ICU dtors below.
- **Guarded copy-out + return field** 0x141db3190: `if (Out) *Out = Self->FieldB8;
  return Self->FieldC8;` exact at /O2.
- **Function-pointer-table call** 0x141e35e60: orig loads rax=[rcx] BEFORE
  rcx=[rcx+8], then `call [rax+8]` - the callee comes from the OWNER's table at
  +0, not the inner object's vtable. Virtual-inner-object form reorders the two
  loads (first_diff 0x6); `Self->Table->Slot08(Self->Inner08)` with a plain
  function-pointer field matches exactly at /O2.
- **Guarded vtable tail jmps** 0x14023e2e0/0x1402610d0/0x140261120 (slots
  +8/+0x10/+0x20, edx=1, target at [rcx+0x10]): exact at /O2, same form as N88.

## Relocation-only (SEMANTIC)
- **ICU empty destructors** 0x141d54060 (PluralSelector, vftable 0x142909028;
  UE4.21 plurfmt.cpp:484) and 0x141e44bd0 (ByteSink, vftable 0x1428fca28;
  bytestream.cpp:13): real class-dtor form `virtual ~T()` + pure virtual,
  defined out-of-line empty, at /Od emits the orig 5 instructions exactly
  (first_diff 0xd lea disp, identical-in-order=5). A free-function
  `Self->VTable = X_vftable[]; return Self;` form adds a trailing reload at /Od
  (26B) - the dtor form does not. Differential: patch lea to the vftable,
  rax=BUF + 8 writes equal 8/8. Stock oracle faults (home store clobbers the
  oracle stub's sentinel slot) as expected.
- **Call + global double store** 0x1400dea70: `GlobalDouble = Getter();` exact
  prefix at /O2 (first_diff 0x5 call rel32, identical-in-order=5). Differential:
  stop-at-getter regs equal + stubbed-getter full run (seed global 0xAA, stub
  carries bits of double 1.5+case) 8/8.

## Disclosed codegen collapses (SEMANTIC, differential 8/8)
- **Retained-arg call wrapper** 0x141e53560: orig `push rbp; sub rsp,0x20;
  mov rbp,rdx; call helper; nop; add rsp,0x20; pop rbp; ret`. 15+ forms probed
  (RAII empty/declared dtor, smart-ptr, try/catch, SEH finally, ref/void-cast,
  member, dead branch) at /O2, /O1, /Os, /Ox, /EHsc - all collapse to a tail
  `jmp rel32` (5B) or add EH-state stores. Recorded SEMANTIC via patched-cand
  stop-at-callee (rcx/rdx/r8/r9 equal, rsp_delta 0x30 vs 0 disclosed) + full
  run through the real callee 0x1405c6430 (rax=1, rbp sentinel preserved) 8/8.
- **Global clear with dead stack store** 0x1400f0fe0: orig `sub rsp,0x18;
  xor eax,eax; mov [rsp],rax; mov [rip+g],rax; add rsp,0x18; ret`. No probed
  form (/O1 /O2 /Os /Ox /Od, RAII, try/catch, identity, chained assign,
  struct/array locals) emits xor-reuse with the frame kept; closest is /Od
  (imm store + reload, first_diff 0x4). Recorded SEMANTIC: seeded global
  0xA0+case -> rax/global/stackslot all 0, equal 8/8 vs patched cand.

## Probe pitfall
- cl141 emits one `.text$mn` section PER FUNCTION; the protocol extract snippet
  (first .text section) is correct only for single-function TUs. Multi-function
  probe files silently extract the wrong function - concatenate all .text
  sections when probing, or keep probes to one exported function per file.
