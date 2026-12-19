// src: reasoned <original.asm push rbx / sub rsp,0x20 / mov rbx,rdx / add rcx,0xc8 /
// mov rdx,[rdx] / call 0x14027d880 / mov [rbx],0 / add rsp,0x20 / pop rbx / ret>
// Q14: shaped as take-and-dispatch — rbx holds the pointer argument across the
//   call so it can be nulled afterward (save/reload pattern); statement order
//   and the (unsigned char*) cast are byte-driven shaping.
void FUN_14027d880(void* subobject, void* callback);

void FUN_14025cb00(void* self, void** callback_ptr)
{
    FUN_14027d880((unsigned char*)self + 0xc8, *callback_ptr);
    *callback_ptr = nullptr;
}
