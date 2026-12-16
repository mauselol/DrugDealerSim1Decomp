# Roster-N133 notes (12 functions, all 25 bytes)

Result: 1 byte MATCH, 10 SEMANTIC relocation-only (byte_match=no), 1 failed codegen-only.
Differential script: `obj/semdiff133.py` in that workspace (fresh Uc per run, cand at 0x160000000).

## /Gs0 chkstk tails with a forwarded 5th stack arg probe 0x38 and use r10

0x141aa5980: `mov eax,0x38; call __chkstk; sub rsp,rax; mov r10,[r9+8]; add rsp,0x38; jmp [r10+8]`.
Reproduced relocation-only (first_diff 0x6, 6/6 instructions) at cl141 /O2 /GS- /Gs0 ONLY as a
five-argument forward: `Inner->Slot1(A,B,C,D,E)` where Inner is `*(Inner**)(D+8)` slot 1.
With <=4 forwarded args the probe stays 0x28 and the temp is rax; forwarding all five (incl. the
stack arg) grows the probe to 0x38 and makes r10 the jmp temp. Differential: slot1 seeded to a
fixed target, Arg5 preset at [rsp+8]; stop-at-indirect-target 8/8 (rax=0x38 both runs).
Siblings 0x141ad9510/0x141aee900 (tail with edx=0x16 via `lea edx,[rax-0x12]`) and
0x141adb310 (r9d zeroed) are the plain /Gs0 0x28 forms, first_diff 0x6.

## Descending-table getter needs the (long long) cast form

0x141adafd0: `cmp ecx,0x7d; jae ret0; mov eax,ecx; imul rcx,rax,0x38; lea rax,[rip+0x142d7ab60];
sub rax,rcx; ret`. Relocation-only exact (9/9, first_diff 0xe) only as
`TableBase - (long long)Index * 0x38` with unsigned Index; the plain unsigned multiply
strength-reduces to 32-bit `imul ecx,ecx,0x38` (22B). Differential indices
0,1,2,16,124,125,126,0xffffffff -> base, -0x38/step, 0 beyond.

## String-keyword getters (+8) and chain wrapper

0x141b19000/0x141b19020/0x141b1a270: `return LookupKeyword(Obj,"channels"|"compression"|"dataWindow")+8`
calling helper 0x141b17600; relocation-only (first_diff 0x7). String VAs verified in-image
(0x14286b018/0x14286b008/0x14286afa0). 0x141b13570 forwards `*(Self+8)` through helper 0x141b21720
(`*(P+8)+0x30`) then tail-jmps to the dataWindow getter (first_diff 0x9).
Hook-skip differentials record helper-entry rcx/rdx and final rax=+8.

## Byte MATCH and honest failure

- 0x141b10570 ReverseLowBits byte-MATCHES at cl141 /O2 in do-while form
  `Result=(Result|(Value&1))*2; Value>>=1; --Count; while(Count>0); return Result>>1`.
- 0x141ae2790 IncrementBytesWithCarry FAILED codegen-only: original `neg rcx; lea rdx,[rcx+rax];
  test rdx,rdx; jns` signed-diff loop (25B) is never emitted by cl141/cl144 - pointer-cmp forms
  give 18B `cmp/jae`, signed-diff/index forms strength-reduce to a 31B `mov ecx,7` counter
  (~15 spellings, /O1//Ox//Ob0 probed). Memory differential 8/8 carry cases equal; recorded
  failed/mismatch, not SEMANTIC (not relocation-only).
