// src: reasoned <original.asm push rbx / sub rsp,0x20 / mov rbx,rdx /
// add rcx,0xe0 / mov rdx,[rdx] / call 0x14027d880 / mov [rbx],0 /
// add rsp,0x20 / pop rbx / ret>
// Q14: shaped as take-and-dispatch — the slot pointer (2nd arg) is kept in a
//   callee-saved register (rbx) across the call so the slot can be nulled
//   afterward (save/reload pattern); statement order and the +0xe0 subobject
//   offset are byte-driven shaping matching the original add rcx,0xe0.
//   Callee declaration is Q9 debt (external callee, not reconstructed here).
void FUN_14027d880(void* subobject, void* callback);

void FUN_14025ce50(void* self, void** slot_ptr)
{
    FUN_14027d880((unsigned char*)self + 0xe0, *slot_ptr);
    *slot_ptr = nullptr;
}
