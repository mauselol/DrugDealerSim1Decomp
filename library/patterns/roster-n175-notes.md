# Roster-N175 notes

Slice: twelve 27-byte functions (0x141d598a0..0x141e4adf0). Result: 7 byte MATCH at cl141
(6 at /O2, 1 at /Od), 4 SEMANTIC relocation-only (in-image differential 8/8 each),
1 failed codegen-only.

## Byte matches

- **/Od idiv with home stores**: 0x141d598a0 `long long f(Owner* o, long long v){ return v / o->Divisor28; }`
  matches exactly at cl141 **/Od**: `mov [rsp+0x10],rdx; mov [rsp+8],rcx; mov rax,[rsp+0x10]; cqo;
  mov rcx,[rsp+8]; idiv qword [rcx+0x28]; ret`. MSVC /Od stores rdx before rcx here (rdx is the
  first value used); /O2 drops the homes entirely.
- **Byte reader needs a result variable**: 0x141d5ea90 `unsigned char ReadByte(){ unsigned char v=0;
  if (cur<end) { v=*cur; ++cur; } return v; }` at /O2. The direct early-return form is 24B
  (`mov rdx,[rcx+0x38]` - cursor in rdx, byte straight to eax); the result variable forces the
  original 27B shape (`mov rax,...; movzx edx,[rax]; inc rax; mov [rcx+0x38],rax; movzx eax,dl`
  plus `xor al,al` on the miss path).
- **Two early-return guards beat one expression** for boolean predicates: 0x141e0db50
  `if(!p) return false; if(p->mode!=2) return false; return true;` → original branchy
  `je / cmp / jne / mov al,1 / ret / xor al,al / ret`; the single `p && p->mode==2` expression folds
  to `sete al` (24B).
- **Init guard**: 0x141dff770 needs `int` return + `bool` global to emit `cmp byte [rip+g],0;
  mov eax,1` (bool return emits `mov al,1`, 3B shorter).
- **Indirect tail-target register is a signature clue**: 0x141e00ae0 matches only when the target
  is called with `(Owner, Arg2, Arg3)` - forwarding 3 args keeps rcx/rdx/r8 busy, so MSVC picks
  **r9** for the loaded function pointer (`mov r9,[rax+0x48]; test r9,r9; jmp r9`). 0/1/2-arg forms
  load it into rcx/rdx and are 27B but different bytes.

## Semantic (relocation-only)

All four were RELOCATED_MATCH via 21-relocated-match.py (patched candidate sha256 == original)
and 8/8 in an in-image Unicorn differential (original bytes vs patched candidate at the same VA,
fresh Uc per case, callees hooked where needed):

- 0x141d6cbc0 call 0x141d777d0 then byte clear at +0x80 (callee skipped, entry regs recorded).
- 0x141dff770 rip-global pair + tail jmp 0x141e173c0 (flag seeded 0/1, stop at tail target).
- 0x141e3df14 two call rel32 + `or qword [rax],imm` (real accessors run; final globals equal).
- 0x141e4adf0 /Od wrapper forwarding the first field of the arg struct (callee skipped, rcx recorded).
  /O2 collapses it to an 8-byte tail jmp, so /Od is required.

## Failed honest

- 0x141dd11a0 three-way byte compare: original keeps `cmp r8d,ecx; jge` (32-bit signed compare)
  while cl141 and cl144 always shrink zero-extended byte compares to `cmp r8b,cl; jae` (29B).
  5 source forms (uchar field, int locals, 0xff mask, bool field, 8-bit bitfield) and /Od, /O1,
  cl144 all probed - older-toolchain artifact (see compiler-notes/msvc-quirks.md), not a source error.
