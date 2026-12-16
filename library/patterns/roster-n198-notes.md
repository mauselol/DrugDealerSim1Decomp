# Roster-N198 notes (12 functions, all 29 bytes)

Slice 0x141a485a0..0x141a487c0. All 12 verified SEMANTIC (byte_match=no):
cl141 `/O2 /GS- /Gs0` reproduces the exact 29B shape, `21-relocated-match.py`
reports RELOCATED_MATCH for all 12 (29 bytes identical after patching the 3
rel32 fields), and the in-image stop-at-callee differential is 8/8 for all 12.
Stock oracle faults inside `__chkstk` (UC_ERR_READ_UNMAPPED rip 0x141e39b1c).

## Shape: /Gs0 probe + one lea + tail jmp (12x)

`mov eax,0x28; call __chkstk(0x141e39b00); sub rsp,rax; lea <reg>,[rip+global];
add rsp,0x28; jmp target` - 29 bytes, the probe size 0x28 for 0-4 args.

- lea rdx (global as 2nd arg) -> tail 0x141a49180: 0x141a485a0/600/6a0/710
- lea rcx (global as 1st arg) -> tail 0x141a48b40: 0x141a485d0/630/660/6d0/730
- lea r9  (global as 4th arg) -> tail 0x141a495c0: 0x141a48780/7a0/7c0

Source form: `Target(a, TableG);` / `Target(TableG);` / `Target(a,b,c,TableG);`
with `extern unsigned char TableG[];` and the target declared extern.

Globals (all .rdata, first dword then zeros): 0x1428218e8=0x18, 0x1428216a8=2,
0x142821768=5, 0x142821738=4, 0x1428219a8=-4, 0x1428216d8=0xa. Their owner is
unresolved; callees 0x141a49180/0x141a48b40/0x141a495c0 are in the same
statically-linked blob and all carry their own probes.

## Full-run differential, when the callee emulates cleanly

0x141a48660 (-> 0x141a48b40, table 0x142821768) completes the whole call in
Unicorn: 8/8 cases equal on rax/xmm0out/buffer+arg writes/all GPRs. The other
11 fault identically in orig and cand (same rip) inside the callee, so only
the stop-at-callee differential is claimed for them - do not claim a
completed run you did not observe.

## Tooling pitfall

`12-extract-func-bytes.py` takes ONE VA+size pair; loop over addrs.txt to get
every orig.bin. Keep the exact same filename convention for orig and cand or
`ddscheck.py compare` silently fails with FileNotFoundError.
