# AES-NI asm helpers: non-MSVC register ABI (0x14000f470)

Evidence: 0x14000f470 (tracker size 255, true code 265 bytes to `repz ret` at +263,
nop padding to 0x14000f580) is the 8-block AES-NI decrypt helper called from
0x14000f58d (calls at 0x14000f8ce/0x14000f990) and 0x14001194d (call at 0x140011fa9).

Custom ABI (no prologue, no stack frame, no .pdata entry):
- rcx = decrypt round-key array (OpenSSL AES_KEY rd_key; callers load eax from [key+0xf0])
- eax = MiddleRounds = Nr-1 (9/11/13; odd only - loop terminates when the byte
  counter `-(eax<<4)` plus 0x30/iteration returns to 0)
- xmm2..xmm9 = eight cipher blocks in, eight plain blocks out (callers store them
  from xmm2..xmm9 and zeroize the registers afterwards)

Shape: whiten with key0, software-pipelined loop (2 keys/iteration, blocks 0-1
burst at loop head 0x14000f4c0, blocks 2-7 at 0x14000f4ca, 16-byte-aligned with
10 nops at +70), final AESDEC burst, AESDECLAST burst xmm2..xmm9.

MSVC x64 cannot reproduce it: integer arg 2 goes in rdx (not eax), vector args
only xmm0..xmm3 (rest stack), vector results in xmm0 - attempts (array state,
8x__m128i params, __vectorcall) gave 460/447/442-byte candidates, first_diff 0.
Algorithm verified by custom Unicorn (rcx=keys, eax=9/11/13, xmm2..xmm9=blocks)
vs C++ harness: 9/9 block outputs equal. Stock oracle (13-emulate-func.py)
faults UC_ERR_READ_UNMAPPED at 0x14000f51c, expected: it never sets eax/xmm2..xmm9.
Record failed/custom-ABI, not semantic-verified: not relocation-only, and a
normal-ABI C++ function is not drop-in compatible with the asm callers.
