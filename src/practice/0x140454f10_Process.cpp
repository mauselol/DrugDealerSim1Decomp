// src: reasoned 0x140454f10 - forwards a command to an inner interface twice:
//   slot 2 (no args) then slot 4 (payload + value).
// Evidence: rcx=this, [rcx+8] loaded for both calls, r8d sign-extended into r8
// (64-bit value argument), r9 kept in rsi as the payload argument, xor eax,eax return.
// Flags: /O2 /GS-

struct FInner
{
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4(void* Payload, long long Value) = 0;
};

struct FOuter
{
    void* Field0;  // +0x00
    FInner* Inner; // +0x08
};

int Process(FOuter* Self, int Unused, int Value, void* Payload)
{
    Self->Inner->Slot2();
    Self->Inner->Slot4(Payload, Value);
    return 0;
}
