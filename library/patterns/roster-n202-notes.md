# Roster-N202 notes (12 functions, all 29 bytes)

Result: 12 SEMANTIC verified (byte_match=no, relocation-only), 8/8 differential each.

## /Gs0 probe + lea global + tail jmp (12x)

29B shape `mov eax,0x28; call __chkstk; sub rsp,rax; lea rcx|r8|r9,[rip+global];
add rsp,0x28; jmp rel32` reproduced exactly at cl141 `/O2 /GS- /Gs0` from a plain
C++ wrapper `Target(&g)` / `Target(a,b,&g)` / `Target(a,b,c,&g)`: the declared
arity of the wrapper does not change the 0x28 probe, and a tail call to an
extern keeps every forwarded arg register untouched (only the lea is emitted).
`ddscheck compare` is always `first_diff=0x6` (the chkstk rel32), 6/6
instructions identical-in-order; the lea disp sits at +0x10 and the tail-jmp
disp at +0x19.

Differential recipe (semdiff-style, `diff_test.py` in that workspace): place the
candidate `.text$mn` at 0x160000000, patch its three rel32 fields to the real
chkstk (0x141e39b00) / item / target VAs, hook `__chkstk` (pop the return
address), stop at the target, compare every GPR + rsp + stack window: 8/8 equal
each (rax=0x28 at the target, rsp restored). Stock oracle faults for all 12:
`UC_ERR_READ_UNMAPPED` at rip 0x141e39b1c inside `__chkstk`.

## ASN1_ITEM decode in the shipping image (this OpenSSL build)

Observed field layout of `ASN1_ITEM`: `int itype` +0, `int utype` +4,
`templates` +8, `tcount` (long) +0x10, `funcs` +0x18, `size` +0x20,
`sname` +0x28. The sname strings live in .data ("RSA", "RSA_PSS_PARAMS",
"RSA_OAEP_PARAMS", "DSA", "DSA_SIG", "PKCS7_SIGN_ENVELOPE", ...), so a
`lea reg,[rip+global]` wrapper can be identified as an ASN.1 per-type function:
the global decodes to itype/utype/tcount/size/sname, and the tail target is
either the `ASN1_item_new` helper (rcx=item), `ASN1_item_d2i` (r9=item) or
`ASN1_item_i2d` (r8=item). The 12 wrappers are the IMPLEMENT_ASN1_FUNCTIONS
generated new/d2i/i2d functions for RSAPrivateKey, RSAPublicKey,
RSA_PSS_PARAMS, RSA_OAEP_PARAMS and the DSA key types.

Evidence: 0x141a67ac0..0x141a67e90 (items 0x1428263a0, 0x142826410,
0x1428264c0, 0x142826550, 0x142826610, 0x142826700, 0x1428267e0,
0x142826900); helpers 0x141a48b40 (new), 0x141a495c0 (d2i), 0x141a4b7f0 (i2d).
