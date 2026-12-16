# Roster-N177 notes (12 functions, all 28 bytes)

Slice 0x14048f5c0..0x1409ef080. Result: 3 byte MATCH (2 at cl141, 1 at cl144), 9 SEMANTIC
relocation-only wrappers (in-image differential 8/8 each).

## Byte-MATCH forms observed
- 0x1407ea170 `ReleaseRefCountedPointer` MATCH at cl141 /O2:
  `mov rcx,[rcx+0x18]; test; je; sub dword [rcx+0xc],1; jne; mov rax,[rcx]; mov edx,1; jmp [rax+8]`.
  Source: `If (P && --P->RefCount == 0) P->Destroy(1);` with `virtual void Destroy(int)`.
  The argument width decides the tail-call setup: a `bool` parameter emits `mov dl,1`
  (2B, 25B function) while `int` emits `mov edx,1` (5B) - the int form reproduces the
  28-byte original exactly.
- 0x14048f5c0 `ResetState` MATCH at cl141 /O2: struct is packed
  (`#pragma pack(4)`): byte +0x60, qword +0x64 (unaligned!), int +0x6c. Natural
  alignment puts the qword at +0x68 and misses. The float parameter sits in xmm1
  (second argument slot), so the signature is `(Self*, float Value)` - MSVC x64
  assigns every argument position its own register (slot 2 -> xmm1).
- 0x140907330 `GetLastEntrySum` MATCH only at cl144 /O2 (recorded `compiler=14.44`):
  `if (Num) { unsigned n=Num; int i=n-1; int* p=(int*)&Data[i]; return p[1]+p[0]; } return 0;`
  cl141 always folds `Num-1` into the addressing mode (`[rax+rdx*8-8]`) and hoists
  `movsxd` before the `test`; cl144 keeps `mov eax,[rcx+8]; test; je; dec eax;
  movsxd rdx,eax` and the unfolded `[rax+rdx*8]`. Caller 0x140945d40 fills the
  {Data,Num} pair via 0x140907720, sums the last pair and frees Data.

## Relocation-only wrappers (9, SEMANTIC)
In-image differential via `semdiff.py` (this workspace): map the PE at its VAs,
place the patched candidate at a scratch VA (0x160000000), run both with the
stock case setup, intercept every call/jmp INSTRUCTION, snapshot all GPRs +
xmm0-3 + stack args, stub the callee (call: set RIP to next insn and a controlled
RAX; jmp: stop), compare traces/final/writes. 8/8 on all 9.

Pitfalls learned:
- **Unicorn does not fire UC_HOOK_CODE on unmapped addresses.** Hooking the
  callee ENTRY fails for IAT calls (slot value like 0x2b49184 is unmapped in the
  file image). Intercept the call instruction itself instead - uniform for
  direct, IAT and tail-jump cases.
- **MSVC x64 stack args start at [rsp+0x28] at callee entry** (return address 8
  + 32-byte shadow/home space), not [rsp+8]. This is what makes an 8-parameter
  function's last arg read `[rsp+0x48]` after `sub rsp,0x28`.
- Member-call form matters for operand order: `CVar->SetName(L"...")` emits
  `call getter; mov rcx,rax; lea rdx,[rip+str]`, while `Set(CVar, L"...")` emits
  the `lea` before `mov rcx,rax` (first_diff at 0x9).
- `Flag & 1` with an `unsigned int` parameter reproduces a `movzx edx,[rsp+..];
  and dl,1` exactly (same bytes as a 1-bit bitfield parameter).
