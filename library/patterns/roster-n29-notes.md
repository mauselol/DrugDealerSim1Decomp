# Roster-N29 notes (14-byte slices, 2026-12-15)

- 16-byte pair copy-in/out byte-MATCHES at cl141 /O2 as a plain struct copy:
  `struct FPair16 { unsigned long long First, Second; }; *Out = Self->Field; return Out;`
  (and the setter mirror `Self->Field = *Source; return Self;`) emits
  `movups xmm0,[...]; mov rax,<other>; movups [...]` with no intrinsic needed.
  Evidence: 0x1407fa4a0, 0x1407fdd50 (8-byte variant, plain integer copy), and
  setters 0x14081c3b0/0x14081c5f0/0x14081c760/0x14081ca70/0x14081ca80 all MATCH.
- Sized-release thunks 0x1407ea250/0x1407ea260/0x1407ea460:
  `mov rcx,[rcx+0x10]; mov edx,<0x10|0x0e|0x08>; jmp 0x1404665b0` - modelling the
  callee as `(void*, unsigned int)` gives prefix-identical candidates
  (first_diff 0xa, jmp rel32 only); 8/8 stop-at-callee differentials equal.
  Stock oracle crashes inside the real free at 0x1404ec6c5.
- Stack-bool forwarding thunk 0x1408126c0: an 8-argument forward whose 8th
  parameter is `bool` compiles at cl141 /O2 to exactly
  `movzx eax,byte [rsp+0x40]; mov [rsp+0x40],al; jmp target` (first_diff 0xa);
  8/8 stop-at-callee differentials equal incl. zero-extended rax and the
  rewritten stack byte. Stock oracle crashes inside the target at 0x140811988.
- Bit4 setter 0x1407ec090 byte-MATCHES only with an `unsigned char` parameter:
  `Flags &= 0xEF; Flags |= (unsigned char)((Value & 1) << 4);` - a `bool`
  parameter lets the compiler drop the `and dl,1` (11-byte candidate).
