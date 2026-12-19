# roster-N157 notes (26-27 byte slice)

12 functions, 26-27 B each. 3 byte MATCH, 6 SEMANTIC, 3 failed honest.

- **Byte MATCH (3)** at cl141 /O2:
  - 0x14031e040 signed-index pair getter:
    `if (Index < 0 || Index >= Self->Count) return nullptr; return Self->Entries[Index].First;`
    Pair array at +0x30, count at +0x38, 16-byte stride (`movsxd`+`add rdx,rdx`+`[rax+rdx*8]`).
  - 0x140263b50 callback invoker: `Self->Callback8(Flag, Context); return true;` (fn-ptr at +8).
    The double `movzx eax,dl; movzx ecx,al` appears only when BOTH the wrapper param and the
    callback param are byte-width (`unsigned char` or `bool`); an `int` wrapper param emits
    `mov eax,edx` and is 26 B.
- **SEMANTIC (6)**:
  - 0x14031a830 null-guarded float getter (inner ptr +0x580, value at inner+0x28, fallback
    global float 15.0f at 0x141ee38f8): unicorn oracle vs C++ harness 8/8 xmm0
    (seeded pointer buffer, null inner, crafted 1.0/-100/0/inf/nan/-0).
  - 0x1402b7ab0 / 0x1403232f0 / 0x140323310 begin+tail-call adapters
    (`Begin(); End(Object);`): RELOCATED_MATCH, in-image stop-at-callee differential 8/8
    (all 16 GPRs equal at both callee entries and at the sentinel).
  - 0x141e54bd0 / 0x141e55b20 / 0x141e56340 `catch(...)` funclets: a plain
    `try { } catch (...) { }` at cl141 /O2 /EHsc emits the identical 26-byte `.text$x` funulet
    `mov [rsp+10],rdx; push rbp; sub rsp,20; mov rbp,rdx; lea rax,[catch block]; add rsp,20; pop rbp; ret`
    - only the lea rel32 differs. RELOCATED_MATCH + in-image differential 8/8 each.
    The multi-`.text*` window needs `--func-offset <len(.text$mn)>` for 21-relocated-match.py.
- **Failed honest (3)**:
  - 0x14025bdc0 / 0x1402830b0 vtable dispatch thunks (slot +0x130 / +0x108, return false):
    original `mov r9,[rcx]; call [r9+slot]` (27 B); cl141 always emits
    `mov rax,[rcx]; call [rax+slot]` (26 B, first_diff 0x4). 12+ forms probed (real virtual
    call, table pointer, fn-ptr cast, member pointer, /O1, /Ox, const/base/local variants,
    9 return types incl R16/R24). A byte-pattern scan shows no rax-form anywhere else in the
    image either - suspected LTCG / different MSVC build.
  - 0x140045d20 entry fragment: `test dword [rsp+0x30],7; je 0x140045d40; xor eax,eax; ret` + nops.
    No .pdata RUNTIME_FUNCTION starts at or covers it; nearest EH regions begin 0x140045d4d and
    0x140045f4d (both handler 0x1400476c0). Taken path continues into a large dynamic-stack
    EH body, so the 27-byte fragment cannot be reproduced standalone.
