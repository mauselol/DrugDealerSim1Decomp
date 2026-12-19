// src: reasoned from original.asm
// Original size: 39 bytes
// Flags: /Od /GS- (unoptimized build; /O2 emits 8B cmp/setz/ret without frame)
// Returns true (1) if dword at offset 0xC is zero, else false (0)
// Q14: original has home store (mov [rsp+8],rcx), 0x18-byte frame, byte stores for result local (mov byte [rsp],1/0),
//      and movzx load - only /Od preserves this; /O2 drops frame + uses setz (8B: 83790800 0f94c0 c3)

struct EntityView {
    void* VTable;           // +0x00
    unsigned long pad_08;   // +0x08
    unsigned long Field_C;  // +0x0C
};

unsigned char IsFieldCZero(const EntityView* self) {
    unsigned char result;
    if (self->Field_C == 0) {
        result = (unsigned char)1;
    } else {
        result = (unsigned char)0;
    }
    return result;
}
