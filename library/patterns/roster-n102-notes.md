# Roster-N102 notes (12 functions, all 22 bytes)

Result: 5 byte MATCH at cl141 /O2, 7 SEMANTIC (byte_match=no).

## Byte MATCH
- Guarded vtable tail jmps: inner +0xe8 slot +0x78 bool else false (early-return form,
  0x1418be840); inner +0x10 slot +0x70 arg 1 (0x1418cd300).
- Byte setter 0x14196fb00 (+0x44, then guarded inner(+0x1d8)+0x3d0; cl141 hoists the
  inner load before the self store when the local is declared first).
- Pointer compare-and-store 0x1419cc680 (+0x80): fallthrough
  `bool Result=false; if (Field!=Value){ Field=Value; Result=true; } return Result;`
  emits je-to-xor layout exactly; the early-return form emits jne layout (first_diff 0x7).
- Mode guard 0x1419e60d0: `Mode==2||Mode==4` return compiles to
  `lea eax,[r8-2]; test eax,0xfffffffd; je ret` then tail-jmp slot +0x3c0 - byte exact.

## SEMANTIC relocation/compaction
- Pair call-frame forwarders returning true (0x1417c7ee0->0x1417c6d40,
  0x14185ce60->0x141544a50, first_diff 0xb) and indexed tail 0x141a23790
  (array +0x1c8, signed index, jmp rel32 first_diff 0x12): patched-candidate
  in-image stop-at-callee differentials 8/8 (fresh Uc per run, cand at 0x160000000;
  patch offsets: call disp +0xb/next +0xf, indexed-tail jmp disp +0x12/next +0x16).
- Stack-probe entry fragments 0x141a337b0/0x141a3c5e0/0x141a3d950/0x141a3d970:
  `mov eax,0x28; call __chkstk(0x141e39b00); sub rsp,rax; add rsp,0x28; jmp body`.
  Six cl141 `_alloca` forms do NOT emit this (constant alloca becomes fixed frame /
  rbp frame). Candidate is the plain 5-byte tail jmp. Stop-at-body differential 8/8
  with __chkstk hook-skipped: hook must POP the return address (rsp+=8) when it
  redirects RIP, else rsp is off by -8. rcx/rdx/r8/r9/rsp/xmm0/writes equal at body;
  rax orig=0x28 vs cand incoming is dead because every body starts with
  `mov eax,0x20/0x28` before any rax read. Probe page-touch side effect disclosed,
  not reproduced. Stock oracle faults inside chkstk (gs:[0x10] read unmapped).
