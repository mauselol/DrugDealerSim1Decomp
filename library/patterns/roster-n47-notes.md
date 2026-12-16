# Roster N47 notes (12 x 16-byte mirror setters)

All 12 functions are 16-byte setters of one shape (byte-MATCH at v141 /O2 /GS-):

```
mov byte ptr [rcx+own], dl        ; or mov dword ptr [rcx+own], edx (one case)
mov rax, qword ptr [rcx+child]
test rax, rax
je  +3
mov dword ptr [rax+tgt], edx      ; byte form: mov byte ptr [rax+tgt], dl
ret
```

C++ that reproduces it exactly (v141):

```cpp
void Set(FOwner* Owner, unsigned int Value)
{
    unsigned char& StoredByte = Owner->ByteField;  // reference to the field
    StoredByte = (unsigned char)Value;
    if (Owner->Child != nullptr)
        Owner->Child->Mirrored = Value;
}
```

## Codegen quirk (reusable)

Writing the byte store through a **reference local** keeps the store *before* the
child-pointer load. A direct `Owner->ByteField = (unsigned char)Value;` lets the
optimizer hoist `mov rax,[rcx+child]` above the store (both v141 and v144), giving
`load; store; test; ...` instead of the original `store; load; test; ...`.
The reference makes the byte lvalue's address opaque, so the load cannot be
reordered across it. Same trick works for the dword store if the original order
is store-then-load; for the one dword+dword function (0x141050490) the original
is load-first and the plain source already matches.

Evidence: 0x14104d680 (`885148488b41504885c07403895048c3`) and 11 siblings;
direct-field variants tested at cl141 gave `488b4150885148...`.
