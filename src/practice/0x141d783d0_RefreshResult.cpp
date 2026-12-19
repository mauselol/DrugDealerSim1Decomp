// src: reasoned 0x141d783d0 (38B, /O2 /GS-)
// original.asm: push rbx; sub rsp,0x20; mov rax,rdx; mov rbx,rcx;
//   xor r9d/r8d/edx,edx; mov rcx,rax; call [rax+0x68]; mov [rbx+0x2e8],eax; ret
// a2 (rdx) is an object whose +0x68 holds a callable; invoked as (self=a2,0,0,0).
// Result (int) stored into a1 (rcx) +0x2e8. Indirect call => no relocation field.

typedef int (__fastcall* InvokeFn)(void* self, int a, int b, int c);

struct OwnerView {            // a1
    char pad_000[0x2e8];      // Q5: private view, real offsets
    int  Result_2e8;          // +0x2e8 : receives invoke result
};

struct CallableView {         // a2
    char     pad_000[0x68];
    InvokeFn Invoke_68;       // +0x68 : function pointer, called (self,0,0,0)
};

void RefreshResult(OwnerView* a1, CallableView* a2) {
    a1->Result_2e8 = a2->Invoke_68(a2, 0, 0, 0);
}
