# Roster-N58 notes (17-18B slice)

- CRT `_read`/`_write` wrappers 0x141dfa1e0 / 0x141dfa240: `__declspec(dllimport)`
  declaration + `long long` return emits exactly `sub rsp,0x28; call [rip+__imp]; cdqe;
  add rsp,0x28; ret` at cl141 /O2 (17B, first_diff 0x6, instructions identical-in-order=5).
  The cdqe sign-extend prevents the tail-jmp collapse that plain wrappers suffer.
  IAT slots 0x141ea3648 / 0x141ea3658 hold hint RVAs (0x2b4bcfa / 0x2b4bd02) in the file
  image, so the stock oracle crashes FETCH at those VAs; stop-at-slot-content
  differential (patched cand disp32 to the same slot) 8/8 incl. rsp.
- `Allocate152` 0x141e322a0: dllimport `calloc(1,0x98)` emits
  `mov edx,0x98; mov ecx,1; jmp [rip+slot]` byte-identical except disp32 (0xd).
- Six `ResetHelperOnFieldXX` wrappers to callee 0x140258d70 (+0x08/0x68/0x50/0x80/0x20/0x38):
  cl141 /O2 sibcalls to `add rcx,off; jmp rel32` (9B; +0x80 uses the orig `sub rcx,-0x80`
  encoding). SEMANTIC by stop-at-callee (rsp_delta -0x30 inherent) PLUS full-run through
  the real callee: identical rax/writes/err/rip 8/8 (clean-to-sentinel or identical
  UC_ERR_READ_UNMAPPED rip 0x140258da3 inside the callee on pattern args).
- `CallFunctionAt08` 0x14023e810 (`mov rax,rcx; mov rcx,rdx; call [rax+8]` in a frame):
  /O2 tail-jmps `48ff6008`. Seeding `[BUF+8]` with a `ret` stub page gives a clean
  stop-at-slot + full-run differential 8/8 (final rsp equal, rax=self).
- Byte MATCH at /O2: `ClearFieldsA58A60` 0x141e13d90 (xor eax + 2 qword stores, struct
  array of 331 qwords before FieldA58) and `CopyValue08IfModeIsOne` 0x1402a0370.
